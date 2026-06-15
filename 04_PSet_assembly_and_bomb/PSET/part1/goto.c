// Write a C program using the goto command and a label.

int main() {
    int x = 0;
    start:
        x++;
        if (x < 5) {
            goto start;
        }

    return 0;
}