#include "process.h"


typedef struct {
    char **paths;
    int top;
    int size;
    int capacity;
} stack;

int pushd(stack *s, char *path);
int popd(stack *s);

stack *init_stack(void);
void stack_push(stack *s, char *path);
char *stack_pop(stack *s);
void destroy_stack(stack *s);
char *stack_peek(stack *s);

int simple(const CMD *cmd, stack *s);
int subcommand(const CMD *cmd);
int pipe_line(const CMD *cmd);
int sep_end(const CMD *cmd);
int sep_bg(const CMD *cmd);
int sep_and(const CMD *cmd);
int sep_or(const CMD *cmd);
int redirect(const CMD *cmd);
int exit_status(int pid, int *status);
void apply_locals(const CMD *cmd);
void restore_locals(const CMD *cmd, char **saved_vals, bool *had_value);

int set_status(int code);
int report_error(const char *label);
int builtin_error(const char *message);
void restore_stdio(int saved_stdin, int saved_stdout);

stack *dir_stack = NULL;
int process_depth = 0;

int set_status(int code) {
    char buf[10];
    snprintf(buf, sizeof(buf), "%d", code);
    setenv("?", buf, 1);
    return code;
}

int report_error(const char *label) {
    int err = errno;
    perror(label);
    errno = err;
    return err;
}

int builtin_error(const char *message) {
    fprintf(stderr, "%s\n", message);
    return 1;
}

void restore_stdio(int saved_stdin, int saved_stdout) {
    dup2(saved_stdin, STDIN_FILENO);
    dup2(saved_stdout, STDOUT_FILENO);
    close(saved_stdin);
    close(saved_stdout);
}

void apply_locals(const CMD *cmd) {
    for (int i = 0; i < cmd->nLocal; i++) {
        setenv(cmd->locVar[i], cmd->locVal[i], 1);
    }
}

void restore_locals(const CMD *cmd, char **saved_vals, bool *had_value) {
    for (int i = 0; i < cmd->nLocal; i++) {
        if (had_value[i]) {
            setenv(cmd->locVar[i], saved_vals[i], 1);
            free(saved_vals[i]);
        } else {
            unsetenv(cmd->locVar[i]);
        }
    }
    free(saved_vals);
    free(had_value);
}

int process(const CMD *cmd) {

    int status;
    pid_t pid;
    bool is_outermost = (process_depth == 0);

    if (is_outermost) {
        signal(SIGINT, SIG_IGN);
    }
    process_depth++;

    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        fprintf(stderr, "Completed: %d (%d)\n", pid, STATUS(status));
    }
    
    if (dir_stack == NULL) {
        dir_stack = init_stack();
    }

    int code = 0;
    if (cmd->type == SEP_END) {
        code = sep_end(cmd);
    }

    else if (cmd->type == SEP_BG) {
        code = sep_bg(cmd);
    }

    else if (cmd->type == SEP_AND) {
        code = sep_and(cmd);
    }

    else if (cmd->type == SEP_OR) {
        code = sep_or(cmd);
    }

    else if (cmd->type == PIPE) {
        code = pipe_line(cmd);
    }

    else if (cmd->type == SUBCMD) {
        code = subcommand(cmd);
    }

    else if (cmd->type == SIMPLE) {
        code = simple(cmd, dir_stack);
    }

    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        fprintf(stderr, "Completed: %d (%d)\n", pid, STATUS(status));
    }

    process_depth--;
    if (is_outermost) {
        signal(SIGINT, SIG_DFL);
    }
    return code;
}

int exit_status(int pid, int *status) {
    waitpid(pid, status, 0);
    int code = STATUS(*status);
    return set_status(code);
}

int redirect(const CMD *cmd) {
    if (cmd->fromType == RED_IN) {
        int new_fd_in = open(cmd->fromFile, O_RDONLY);
        if (new_fd_in < 0) {
            return report_error(cmd->fromFile);
        }
        dup2(new_fd_in, STDIN_FILENO);
        close(new_fd_in);
    }
    else if (cmd->fromType == RED_IN_HERE) {
        char template[] = "MAGIC_XXXXXX";
        int new_fd_in = mkstemp(template);


        if (new_fd_in < 0) {
            return report_error("mkstemp");
        }
        
        write(new_fd_in, cmd->fromFile, strlen(cmd->fromFile));
        lseek(new_fd_in, 0, SEEK_SET);
        dup2(new_fd_in, STDIN_FILENO);
        close(new_fd_in);
        unlink(template);
    }

    if (cmd->toType == RED_OUT) {
        int new_fd_out = open(cmd->toFile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (new_fd_out < 0) {
            return report_error(cmd->toFile);
        }
        dup2(new_fd_out, STDOUT_FILENO);
        close(new_fd_out);
    }
    else if (cmd->toType == RED_OUT_APP) {
        int new_fd_out = open(cmd->toFile, O_WRONLY | O_CREAT | O_APPEND, 0644);
        if (new_fd_out < 0) {
            return report_error(cmd->toFile);
        }
        dup2(new_fd_out, STDOUT_FILENO);
        close(new_fd_out);
    }
    return 0;
}

int simple(const CMD *cmd, stack *s) {
    int status;

    char *myargv[cmd->argc + 1];
    for (int i = 0; i < cmd->argc; i++) {
        myargv[i] = cmd->argv[i];
    }
    myargv[cmd->argc] = NULL;
    

    int saved_stdin = dup(STDIN_FILENO);
    int saved_stdout = dup(STDOUT_FILENO);
    bool is_builtin = strcmp(myargv[0], "cd") == 0 || strcmp(myargv[0], "pushd") == 0 || strcmp(myargv[0], "popd") == 0;
    char **saved_vals = NULL;
    bool *had_value = NULL;

    if (is_builtin) {
        saved_vals = malloc(cmd->nLocal * sizeof(char *));
        had_value = malloc(cmd->nLocal * sizeof(bool));
        for (int i = 0; i < cmd->nLocal; i++) {
            char *value = getenv(cmd->locVar[i]);
            if (value != NULL) {
                had_value[i] = true;
                saved_vals[i] = strdup(value);
            } else {
                had_value[i] = false;
                saved_vals[i] = NULL;
            }
        }
        apply_locals(cmd);

        int code = redirect(cmd);
        if (code != 0) {
            restore_stdio(saved_stdin, saved_stdout);
            restore_locals(cmd, saved_vals, had_value);
            return set_status(code);
        }
    }

    if (strcmp(myargv[0], "cd") == 0) {
        if (cmd->argc > 2) {
            restore_stdio(saved_stdin, saved_stdout);
            restore_locals(cmd, saved_vals, had_value);
            return set_status(builtin_error("cd: too many arguments"));
        }
        char *target = cmd->argv[1];
        if (target == NULL) {
            target = getenv("HOME");
            if (target == NULL) {
                restore_stdio(saved_stdin, saved_stdout);
                restore_locals(cmd, saved_vals, had_value);
                return set_status(builtin_error("cd: HOME not set"));
            }
        }
        if (chdir(target) != 0) {
            int code = report_error("cd");
            restore_stdio(saved_stdin, saved_stdout);
            restore_locals(cmd, saved_vals, had_value);
            return set_status(code);
        }
        restore_stdio(saved_stdin, saved_stdout);
        restore_locals(cmd, saved_vals, had_value);
        return set_status(0);
    } else if (strcmp(myargv[0], "pushd") == 0) {
        if (cmd->argc != 2) {
            restore_stdio(saved_stdin, saved_stdout);
            restore_locals(cmd, saved_vals, had_value);
            return set_status(builtin_error("pushd: expected 1 argument"));
        }
        int code = pushd(s, cmd->argv[1]);
        restore_stdio(saved_stdin, saved_stdout);
        restore_locals(cmd, saved_vals, had_value);
        return set_status(code);
    } else if (strcmp(myargv[0], "popd") == 0) {
        if (cmd->argc != 1) {
            restore_stdio(saved_stdin, saved_stdout);
            restore_locals(cmd, saved_vals, had_value);
            return set_status(builtin_error("popd: too many arguments"));
        }
        if (s->size == 0) {
            restore_stdio(saved_stdin, saved_stdout);
            restore_locals(cmd, saved_vals, had_value);
            return set_status(builtin_error("popd: directory stack empty"));
        }
        int code = popd(s);
        restore_stdio(saved_stdin, saved_stdout);
        restore_locals(cmd, saved_vals, had_value);
        return set_status(code);
    }

    pid_t pid = fork();
    if (pid == -1) {
        return set_status(report_error("fork"));
    }

    if (pid == 0) {
        apply_locals(cmd);
        signal(SIGINT, SIG_DFL);

        int code = redirect(cmd);
        if (code != 0) {
            exit(code);
        }
    
        execvp(myargv[0], myargv);
        code = errno;
        perror(myargv[0]);
        exit(code);
    }
    return exit_status(pid, &status);
}

int subcommand(const CMD *cmd) {
    int status;
    int pid = fork();
    if (pid == -1) {
        return set_status(report_error("fork"));
    }

    if (pid == 0) {
        for (int i= 0; i < cmd->nLocal; i++) {
            setenv(cmd->locVar[i], cmd->locVal[i], 1);
        }

        int redirect_code = redirect(cmd);
        if (redirect_code != 0) {
            exit(redirect_code);
        }

        int code = process(cmd->right);
        exit(code);
    }
    return exit_status(pid, &status);
}

int pipe_line(const CMD *cmd) {
    int fds[2];
    if (pipe(fds) < 0) {
        return set_status(report_error("pipe"));
    }

    int pid1 = fork();
    if (pid1 == -1) {
        close(fds[0]);
        close(fds[1]);
        return set_status(report_error("fork"));
    }

    if (pid1 == 0) {
        dup2(fds[1], STDOUT_FILENO);
        close(fds[0]);
        close(fds[1]);
        int code = process(cmd->left);
        exit(code);
    }

    int pid2 = fork();
    if (pid2 == -1) {
        int status;
        close(fds[0]);
        close(fds[1]);
        waitpid(pid1, &status, 0);
        return set_status(report_error("fork"));
    }

    if (pid2 == 0) {
        dup2(fds[0], STDIN_FILENO);
        close(fds[1]);
        close(fds[0]);
        int code = process(cmd->right);
        exit(code);
    }

    int left_status;
    int right_status;
    close(fds[0]);
    close(fds[1]);
    waitpid(pid1, &left_status, 0);
    waitpid(pid2, &right_status, 0);

    int left_code = STATUS(left_status);
    int right_code = STATUS(right_status);
    if (right_code != 0) {
        return set_status(right_code);
    }
    return set_status(left_code);
}

int sep_end(const CMD *cmd) {
    int code = process(cmd->left);
    process(cmd->right);
    return code;
}

int sep_bg(const CMD *cmd) {
    int pid = fork();
    if (pid == -1) {
        return report_error("fork");
    }
    if (pid != 0) {
        fprintf(stderr, "Backgrounded: %d\n", pid);
    }
    if (pid == 0) {
        int code = process(cmd->left);
        exit(code);
    }
    if (cmd->right != NULL) {
        process(cmd->right);
    }
    return 0;
}

int sep_and(const CMD *cmd) {
    int code = process(cmd->left);
    if (code == 0) {
        return process(cmd->right);
    }
    return code;
}

int sep_or(const CMD *cmd) {
    int code = process(cmd->left);
    if (code != 0) {
        return process(cmd->right);
    }
    return code;
}

int pushd(stack *s, char *path) {
    char *cwd = getcwd(NULL, 0);
    if (cwd == NULL) {
        return report_error("getcwd");
    }
    if (chdir(path) != 0) {
        int code = report_error("pushd");
        free(cwd);
        return code;
    }
    stack_push(s, cwd);
    char *new_cwd = getcwd(NULL, 0);
    if (new_cwd == NULL) {
        return report_error("getcwd");
    }
    printf("%s", new_cwd);
    for (int i = 0; i < s->size; i++) {
        printf(" %s", s->paths[i]);
    }
    printf("\n");
    free(new_cwd);
    return 0;
}


int popd(stack *s) {
    char *path = stack_peek(s);
    if (chdir(path) != 0) {
        return report_error("popd");
    }
    path = stack_pop(s);
    char *cwd = getcwd(NULL, 0);
    if (cwd == NULL) {
        int code = report_error("getcwd");
        free(path);
        return code;
    }
    printf("%s", cwd);
    for (int i = 0; i < s->size; i++) {
        printf(" %s", s->paths[i]);
    }
    printf("\n");
    free(cwd);
    free(path);
    return 0;
}



stack *init_stack(void) {
    stack *s = malloc(sizeof(stack));
    if (s == NULL) {
        DIE("malloc failed: %s", strerror(errno));
    }
    s->top = -1;
    s->size = 0;
    s->capacity = 100;
    s->paths = malloc(s->capacity * sizeof(char *));
    return s;
}

void stack_push(stack *s, char *path) {
    if (s->top >= 0.75 * s->capacity) {
        s->capacity *= 2;
        s->paths = realloc(s->paths, s->capacity * sizeof(char *));
        if (s->paths == NULL) {
            DIE("realloc failed: %s", strerror(errno));
        }
    }
    s->top++;
    s->paths[s->top] = path;
    s->size++;
}

char *stack_peek(stack *s) {
    if (s->top == -1) {
        DIE("stack underflow %s", strerror(errno));
        return NULL;
    }
    return s->paths[s->top];
}

char *stack_pop(stack *s) {
    if (s->top == -1) {
        DIE("stack underflow %s", strerror(errno));
        return NULL;
    }

    char *path = s->paths[s->top];
    s->top--;
    s->size--;
    return path;
}

void destroy_stack(stack *s) {
    for (int i = 0; i < s->size; i++) {
        free(s->paths[i]);
    }
    free(s->paths);
    free(s);
}