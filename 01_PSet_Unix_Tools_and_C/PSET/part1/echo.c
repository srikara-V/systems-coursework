/* Add your program here!

Compile with:
  gcc -g echo.c -o myecho
Run with
  ./myecho "Hello Terminal World"

Test your output by running the shell script:
  sh echo.sh

My expectation is that this is a relatively short program (10-15 lines).
If you need a primer on finding how to deal with arguments to a program,
you can review the resource here:
https://www.youtube.com/watch?v=E8E1ysePIEI&list=PLvv0ScY6vfd8M-Mi_Vyrg7KgISTW3Sklt&index=6&t=2s

*/

#include <stdio.h>


int main(int argc, char** argv){
  for (int i = 1; i < argc; i++)
  {
    printf("%s", argv[i]);
    if (i < argc - 1)
    {
      printf(" ");
    }
  }
  printf("\n");
  return 0;
}

