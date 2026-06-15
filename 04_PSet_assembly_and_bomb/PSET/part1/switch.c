// Write a C program using a switch statement

int main() {
    int num = 2;
    int result = -1;

    switch(num) {
        case 1:
            result = 10;
            break;
        case 2:
            result = 20;
            break;
        case 3:
            result = 30;
            break;
        default:
            result = 0;
            break;
    }

    return 0;
}