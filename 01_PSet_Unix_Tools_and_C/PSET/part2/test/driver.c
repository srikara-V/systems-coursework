// @file: ./test/driver.c

// C Standard Library Functions
#include <stdio.h>  // For printf/scanf
#include <string.h> // For string functions to compare against
#include <stdlib.h> // For 'free'

// User includes
#include "cpsc_string.h"

/// testName: paramater for test name output
/// s1      : string literal for input.
int len_test1(const char* testName, const char* s1){
  printf("========== Test: %s =========== \n",testName);

  printf("\t   strlen(\"%s\")= %ld\n",s1,   strlen(s1));
  printf("\tmy_strlen(\"%s\")= %ld\n",s1,cpsc_strlen(s1)); 

  if(strlen(s1)==cpsc_strlen(s1)){
    printf("\nTest Passed\n");
    return EXIT_SUCCESS;
  }else{
    printf("\nTest Failed\n");
    return EXIT_FAILURE;
  }
}


/// testName: paramater for test name output
/// s1      : string literal for input.
/// s2      : string literal for input.
int cmp_test1(const char* testName, const char* s1, const char*s2){
  printf("========== Test: %s =========== \n",testName);

  printf("\t     strcmp(\"%s\",\"%s\")= %d\n",s1,s2,     strcmp(s1,s2));
  printf("\tcpsc_strcmp(\"%s\",\"%s\")= %d\n",s1,s2,cpsc_strcmp(s1,s2)); 
  if(strcmp(s1,s2) == cpsc_strcmp(s1,s2)){
    printf("\nTest Passed\n");
    return EXIT_SUCCESS;
  }else{
    printf("\nTest Failed\n");
    return EXIT_FAILURE;
  }

  return 0;
}

// NOTE: This test is likely to segfault until you
//       implement cpsc_strchr :)
//
/// s1      : string literal for input.
/// w       : character we are searching for the first occurrence.
/// expected: The expected result of the remaining string
int chr_test1(const char* testName, const char* s1, char w, const char* expected){
  printf("========== Test: %s =========== \n",testName);

  printf("\t     strchr(\"%s\",'%c')= %s\n",s1,w,     strchr(s1,w));
  printf("\tcpsc_strchr(\"%s\",'%c')= %s\n",s1,w,cpsc_strchr(s1,w)); 

  // Handle undefined behavior in case of 'NULL' return value. 
  if(expected==NULL && cpsc_strchr(s1,w)==NULL){
    printf("\nTest Passed\n");
    return EXIT_SUCCESS;
  }
  
  if(strcmp(cpsc_strchr(s1,w),expected)==0){
    printf("\nTest Passed\n");
    return EXIT_SUCCESS;
  }else{
    printf("\nTest Failed\n");
    return EXIT_FAILURE;
  }

  return 0;
}

// NOTE: This function will likely segfault until you
//       implement 'my_string_append'
//
/// s1      : string literal for input.
/// s2      : string literal for input
/// expected: The expected result of the string append
int append_test1(const char* testName, const char* s1, const char* s2){
  printf("========== Test: %s =========== \n",testName);
  // Perform our operation with a heap allocated string
  char* heap_string = cpsc_string_append(s1,s2);

  char destination_buffer[50]; // Big enough buffer for two strings for our test harness.
                               //
   // Copy a string into the destination_buffer
  strcpy(destination_buffer,s1);
  strcat(destination_buffer,s2);
  // Set the last character explicitly to NULL so we can do a strcmp in the test framework
  destination_buffer[strlen(s1)+strlen(s2)]='\0';

  printf("\t   destination_buffer= %s\n",destination_buffer);
  printf("\t   heap_string       = %s\n",heap_string); 
  if(strcmp(destination_buffer,heap_string)==0){
    printf("\nTest Passed\n");
    free(heap_string);
    return EXIT_SUCCESS;
  }else{
    printf("\nTest Failed\n");
    free(heap_string);
    return EXIT_FAILURE;
  }

  return 0;
}

int strstr_test1(const char* testName, const char* s1, const char* s2){
  printf("========== Test: %s =========== \n",testName);
  const char* cptr = strstr(s1,s2);
  const char* cpsc_ptr = cpsc_strstr(s1,s2);
  if(strstr(s1,s2)!=NULL){
    printf("Found with strstr: %s\n",cptr);
  }
  if(cpsc_strstr(s1,s2)!=NULL){
    printf("Found with cpsc_strstr: %s\n",cpsc_ptr);
  }

  // Handle case where substrings were not found and both NULL
  if(cptr==NULL && cpsc_ptr==NULL){
    return EXIT_SUCCESS;
  }

  if(strlen(cptr) == strlen(cpsc_ptr)){
    printf("\nTest Passed\n");
    return EXIT_SUCCESS;
  }else{
    printf("\nTest Failed\n");
    return EXIT_FAILURE;
  }
  return 0;
}

int strtok_test1(const char* testName){
  printf("========== Test: %s =========== \n",testName);
  int failure=0;

  // Allocate some buffer of memory big enough for our string, including the null terminating byte.
  // In this example, I am using 'alloca' which will free itself as this is stack allocated memory.
  char* restrict str  = (char*)alloca(sizeof("mike bob jane natalya\0")*sizeof(char));
  
  // strcpy will heap allocate another new string. In practice, I would probably
  // just use alloca again, but if we were to parameterize strtok_test, it would be best
  // to heap allocate to ensure we have enough memory.
  // We will have to remember to 'free(str2)' before our function otherwise terminates.
  strcpy(str,"mike bob jane natalya\0");
  char* str2 = strdup("mike bob jane natalya\0"); // 'strdup' heap allocates

  const char* delimeters=" "; // a single space

  char* pchar      = strtok(str,delimeters);
  printf("pchar initial call    : %s\n",pchar);
  while(pchar != NULL){
    printf("     strtok token: %s\n",      pchar);
    pchar  = strtok(NULL,delimeters);
  }

  char* your_pchar = cpsc_strtok(str2,delimeters);
  printf("your_pchar initial call: %s\n",your_pchar);
  while(your_pchar != NULL){
    printf("cpsc_strtok token: %s\n", your_pchar);
    your_pchar = cpsc_strtok(NULL,delimeters);
  }

  // Free our heap allocated copy from strdup
  free(str2);

  if(0==failure){
    printf("\nTest (tentatively) Passed: Manually verify each token matches\n");
    return EXIT_SUCCESS;
  }else{
    printf("\nTest Failed\n");
    return EXIT_FAILURE;
  }

  return 0;
}







int TestDriver(int operationNumber){
  int returnCode=EXIT_FAILURE;

  switch(operationNumber){
    case 1:
      returnCode = len_test1("strlen1.1 - Basic length test","Hello World!\n");
      break;
    case 2:
      returnCode = len_test1("strlen1.2 - NUL byte test","\0");
      break;
    case 3:
      returnCode = len_test1("strlen1.3 - Empty String","");
      break;
    case 4:
      returnCode = len_test1("strlen1.4 - Longer string","abcdefghijklmnopqrstuvwxyz0123456789");
      break;
    case 5:
      returnCode = cmp_test1("strcmp1.1 - Hello world","hello world!","hello world!");
      break;
    case 6:
      returnCode = cmp_test1("strcmp1.2 - Empty String","","");
      break;
    case 7:
      returnCode = cmp_test1("strcmp1.3 - Nul byte String compare","\0","hello");
      break;
    case 8:
      returnCode = cmp_test1("strcmp1.4 - Different Strings","hi","bye");
      break;
    case 9:
      returnCode = cmp_test1("strcmp1.4 - Different Length Strings","hi","hii");
      break;
    case 10:
      returnCode = chr_test1("chr_test1.1 - Found occurrence", "hello world!", 'w', "world!");
      break;
    case 11:
      returnCode = chr_test1("chr_test1.2 - Not found occurrence", "hello world!", 'Z', NULL);
      break;
    case 12:
      returnCode = append_test1("append_test1.1 - Basic Append", "hello ", "folks!");
      break;
    case 13:
      returnCode = append_test1("append_test1.2 - Append empty strings", "", "");
      break;
    case 14:
      returnCode = append_test1("append_test1.3 - Append NUL byte strings", "\0", "\0");
      break;
    case 15:
      returnCode = strstr_test1("strstr_test1.1 - Found needle in haystack", "hello, how is everyone? ", "how");
      break;
    case 16:
      returnCode = strstr_test1("strstr_test1.2 - Not found needle in haystack", "hello, how is everyone? ", "HOW");
      break;
    case 17:
      returnCode = strtok_test1("strtok_test1 - Basic test");
      break;
     default:
      printf("Undefined test\n");
  }

  printf("===================================\n");

  return returnCode;
}

// Entry point of our program
int main(int argc, char** argv){
  if(argc < 2){
   fprintf(stderr,"Usage: ./bin/driver 1\n");
   fprintf(stderr,"Usage: ./bin/driver 2\n");
   fprintf(stderr,"etc.\n");
   return EXIT_FAILURE;
  }

  // 'atoi' converts a character string to an integer value -- or at least attempts to
  // assuming valid input.
  return TestDriver(atoi(argv[1]));
}