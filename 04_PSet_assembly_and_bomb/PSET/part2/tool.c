// Implement your cycle count tool here.
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *name;
    int total_instructions;
    int total_cycles;
    int count;
} instruction_stats;


int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s <assembly_file>\n", argv[0]);
    return 1;
  }

  instruction_stats table[] = {
    {"ADDL", 1, 1, 0},
    {"ADDQ", 1, 1, 0},
    {"ANDQ", 1, 1, 0},
    {"CMPL", 1, 1, 0},
    {"CMPQ", 1, 1, 0},
    {"CALL", 3, 2, 0},
    {"CPUID", 19, 44, 0},
    {"DECQ", 1, 1, 0},
    {"IDIVL", 40, 30, 0},
    {"IDIVQ", 40, 30, 0},
    {"IMULL", 2, 3, 0},
    {"IMULQ", 2, 3, 0},
    {"INCQ", 1, 1, 0},
    {"JMP", 1, 1, 0},
    {"JNE", 1, 1, 0},
    {"JE", 1, 1, 0},
    {"JF", 1, 1, 0},
    {"JZ", 1, 1, 0},
    {"JLE", 1, 1, 0},
    {"JL", 1, 1, 0},
    {"JG", 1, 1, 0},
    {"JGE", 1, 1, 0},
    {"LEAL", 1, 2, 0},
    {"LEAQ", 1, 2, 0},
    {"MOVL", 1, 4, 0},
    {"MOVQ", 1, 4, 0},
    {"MOVZBL", 1, 4, 0},
    {"NOTL", 1, 2, 0},
    {"NOTQ", 1, 2, 0},
    {"ORL", 1, 2, 0},
    {"ORQ", 1, 2, 0},
    {"PUSHL", 2, 2, 0},
    {"PUSHQ", 2, 2, 0},
    {"POPL", 3, 2, 0},
    {"POPQ", 3, 2, 0},
    {"RDTSCP", 5, 11, 0},
    {"RET", 1, 1, 0},
    {"SHLL", 6, 4, 0},
    {"SHLQ", 6, 4, 0},
    {"SHRL", 6, 4, 0},
    {"SHRQ", 6, 4, 0},
    {"SUBL", 1, 1, 0},
    {"SUBQ", 1, 1, 0},
    {"TESTL", 1, 1, 0},
    {"TESTQ", 1, 1, 0},
    {"XORL", 1, 1, 0},
    {"XORQ", 1, 1, 0}
  };

  size_t num_instructions = sizeof(table) / sizeof(instruction_stats);

  FILE *file = fopen(argv[1], "r");
  if (file == NULL) {
    printf("Error opening file: %s\n", argv[1]);
    return 1;
  }

  char line[256];
  char instruction[256];
  while (fgets(line, sizeof(line), file)) {
    if (sscanf(line, "%s", instruction) == 1) {
      for (int j = 0; instruction[j] != '\0'; j++) {
        instruction[j] = toupper(instruction[j]);
      }
      for (int i = 0; i < num_instructions; i++) {
        if (strcmp(instruction, table[i].name) == 0) {
          table[i].count++;
          break;
        }
      }
    }
  }
  fclose(file);

  int instructions_count = 0;
  int cycles_count = 0;
  for (int i = 0; i < num_instructions; i++) {
    instructions_count += table[i].count * table[i].total_instructions;
    cycles_count += table[i].count * table[i].total_cycles;
    if (table[i].count > 0) {
      printf("%s: %d occurrences, %d instructions, %d cycles\n", table[i].name, table[i].count, table[i].count * table[i].total_instructions, table[i].count * table[i].total_cycles);
    }
  }
  printf("Total Instructions=%d\n", instructions_count);
  printf("Total Cycles=%d\n", cycles_count);

  return 0;
}
