#include <stdio.h>
int main(void) {
float a;
float b;
float result;

printf("Expressions\n");
a = 7;
b = 5;
result = a*b;
if (result==35) {
printf("a*b ==35\n");
}
if (a>0) {
if (b>0) {
printf("a and b are positive\n");
}
}
return 0;
}
