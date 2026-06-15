// Write your hack.c file here and compile it into a shared library(.so)
// We will use the LD_PRELOAD trick to otherwise run your library, and see the winning number be '42' each time.
#include <stdlib.h>

int TopSecretGenerateRandomNumber() {
    return 42;
}