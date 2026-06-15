#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dynamicstring.h"

// #define DEBUG 1			// print extra debug information in tests

// Helper function to print infromation about dynamicstring_t type
void PrintDString(dynamicstring_t* dstring){
#ifdef DEBUG
  printf("dstring buf     : %s\n"   , DynamicString_GetCString(dstring));
  printf("\tdstring capacity: %ld\n"  , DynamicString_GetCapacity(dstring));
  printf("\tdstring length  : %ld\n\n", DynamicString_GetLength(dstring));
#endif
}

// Helper function to print out an array of strings information
void PrintDStrings(dynamicstring_t** array, int size){
#ifdef DEBUG
  for(int i=0; i < size; i++){
    printf("dstring buf     : %s\n"   , DynamicString_GetCString(array[i]));
    printf("\tdstring capacity: %ld\n"  , DynamicString_GetCapacity(array[i]));
    printf("\tdstring length  : %ld\n\n", DynamicString_GetLength(array[i]));
  }
#endif
}

// Function to test the equality of a dynamic_string and a string.
// This will test for 'length' of the allocated memory and characters
// in the dstring. 
// This however, will not test 'capacity' of dstring for correctness. 
int TestEquality(char* cstring, dynamicstring_t* dstring){
  int c_str_length = strlen(cstring);
  if(dstring->length != c_str_length){
    return 0;		
  }

  // Do a character by character comparison
  for(long i=0; i < c_str_length; i++){
    if(cstring[i] != dstring->buf[i]){
      return 0;
    }	
  }	
  return 1;	// Test passed
}

// Test creation of a dynamic string with a 'C string literal'
int unitTest1(int status){
  int result=0;
  dynamicstring_t* dstring = DynamicString_Create("Some test string here.");
  PrintDString(dstring);

  result = TestEquality("Some test string here.",dstring);

  DynamicString_Free(dstring);

  return result;
}

// Test creation of a dynamic string with a C array.
int unitTest2(int status){
  int result=0;
  // Test with a C-style string
  char sample[] = {'3','2','3','0','\0'};

  dynamicstring_t* dstring = DynamicString_Create(sample);
  PrintDString(dstring);

  result = TestEquality("3230",dstring);

  DynamicString_Free(dstring);

  return result;
}

// Test string appending function
int unitTest3(int status){
  int result=0;
  // Test with a C-style string
  char sample[] = {'H','e','l','l','o','\0'};
  dynamicstring_t* dstring = DynamicString_Create(sample);


  DynamicString_AppendDynamicString(dstring," world");    
  PrintDString(dstring);
  DynamicString_AppendDynamicString(dstring," (world 2)");    
  PrintDString(dstring);
  DynamicString_AppendDynamicString(dstring," (world 3)");    
  PrintDString(dstring);

  result = TestEquality("Hello world (world 2) (world 3)",dstring);

  DynamicString_Free(dstring);

  return result;
}

// Test string creation and setting of new string
int unitTest4(int status){
  int result=0;
  // Test our Set function
  char sample[] = {'H','e','l','l','o','\0'};
  dynamicstring_t* dstring= DynamicString_Create(sample);
  PrintDString(dstring);
  DynamicString_Set(dstring,"A whole new longer string");
  PrintDString(dstring);

  result = TestEquality("A whole new longer string",dstring);

  DynamicString_Free(dstring);

  return result;
}

// Test equality of a newly created string with a cstring
int unitTest5(int status){
  int result=0;
  // Test our Set function
  char* sample = "Hello World";
  dynamicstring_t* dstring= DynamicString_Create(sample);

  result = TestEquality(sample,dstring);

  DynamicString_Free(dstring);

  return result;
}

// Test the Appending of one character to a string
int unitTest6(int status){
  int result=0;
  // Test our Set function
  dynamicstring_t* dstring= DynamicString_Create("Hello");
  DynamicString_AppendChar(dstring,'!');
  PrintDString(dstring);

  if(TestEquality("Hello!",dstring)){
    result = 1;
  }else{
    result = 0;
  }

  DynamicString_Free(dstring);

  return result;
}

// Test equality of a c_string with append operation
int unitTest7(int status){
  int result=0;
  // Test our Set function
  char* c_str = "Hello World";
  char* sample1 = "Hello ";
  char* sample2 = "World";
  dynamicstring_t* dstring= DynamicString_Create(sample1);
  DynamicString_AppendDynamicString(dstring,sample2);

  result = TestEquality(c_str,dstring);

  DynamicString_Free(dstring);

  return result;
}

// Test equality of a c_string with append operation
int unitTest8(int status){
  int result=0;
  // Test our Set function
  char* c_str = "Hello World";
  char* sample1 = "HELLO ";
  char* sample2 = "World";
  dynamicstring_t* dstring= DynamicString_Create(sample1);
  DynamicString_AppendDynamicString(dstring,sample2);

  result = !TestEquality(c_str,dstring);

  DynamicString_Free(dstring);

  return result;
}

// Test the 'get' function 
int unitTest9(int status){
  int result=0;
  // Test our Set function
  char* sample1 = "HELLO ";
  dynamicstring_t* dstring= DynamicString_Create(sample1);

  if(DynamicString_Get(dstring,1) == 'E'){
    result = 1;
  }else{
    result = 0;
  }

  DynamicString_Free(dstring);

  return result;
}


// Test the 'slicing' functionality
int unitTest10(int status){
  int result=0;
  // Test our Set function
  dynamicstring_t* dstring= DynamicString_Create("Good Job");
  dynamicstring_t* slice= DynamicString_NewStringFromSlice(dstring,0,4);
  PrintDString(slice);

  if(TestEquality("Good",slice)){
    result = 1;
  }else{
    result = 0;
  }

  DynamicString_Free(dstring);
  DynamicString_Free(slice);

  return result;
}


// Test the string split function 
// for finding the correct number of dynamicstring_t's to split into.
int unitTest11(int status){
  int result=0;
  // Test our Set function
  char* sample1 = "HELLO to everyone who is out there";
  dynamicstring_t* input = DynamicString_Create(sample1);

  // Perform the string split
  dynamicstring_t** output = NULL;
  int count;
  DynamicString_Split(input, " ",&output,&count);
  PrintDStrings(output,count);

  // Test the count
  if(count==7){ 
    result = 1;
  }else{
    result = 0;
  }

  // Free all of the strings that have been allocated
  for(int i=0; i < count ; i++){
    DynamicString_Free(output[i]);
  }
  // Free the allocated pointer for the array of dynamicstring_t's
  if(output !=  NULL){
    free(output);
  }
  // Make sure to finally free the original 'input' string
  DynamicString_Free(input);

  return result;
}

// Test the string split function for all of the strings
int unitTest12(int status){
  int result=0;
  // Test our Set function
  char* sample1 = "HELLO to everyone who is out there";
  dynamicstring_t* input = DynamicString_Create(sample1);

  // Perform the string split
  dynamicstring_t** output = NULL;
  int count;
  DynamicString_Split(input, " ",&output,&count);
  PrintDStrings(output,count);

  // Test the count and choose a random string to compare against
  if(
      TestEquality("HELLO",output[0]) &&
      TestEquality("to",output[1]) &&
      TestEquality("everyone",output[2]) &&
      TestEquality("who",output[3]) &&
      TestEquality("is",output[4]) &&
      TestEquality("out",output[5]) &&
      TestEquality("there",output[6])
    ){
    result = 1;
  }else{
    result = 0;
  }

  // Free all of the strings that have been allocated
  for(int i=0; i < count ; i++){
    DynamicString_Free(output[i]);
  }
  // Free the allocated pointer for the array of dynamicstring_t's
  if(output !=  NULL){
    free(output);
  }

  // Make sure to finally free the original 'input' string
  DynamicString_Free(input);

  return result;
}

// Create a new type for the 'TestSignature'.
// This makes it eas
typedef int(*TestFunctionSignature)(int);

// Some sample tests 
//int (*unitTests[])(int) = // This is the equivalent to below but
// much easier to read in my opinion using
// the 'typedef'.
TestFunctionSignature unitTests[] =
{
  unitTest1,
  unitTest2,
  unitTest3,
  unitTest4,
  unitTest5,
  unitTest6,
  unitTest7,
  unitTest8,
  unitTest9,
  unitTest10,
  unitTest11,
  unitTest12,
  NULL
};


// Entry point to program
int main(int argc, char** argv){
  unsigned int testsPassed = 0;
  unsigned int totalTests  = 0;
  int testNumber =0;

  // Run all tests if no argument is provided
  if(argc == 1){
    // List of Unit Tests to test your data structure
    while(unitTests[testNumber]!=NULL){
      printf("========unitTest %d========\n",testNumber+1);
      if(1==unitTests[testNumber](1)){
        printf("passed test\n");
        testsPassed++;	
      }else{
        printf("failed test, missing functionality, or incorrect test\n");
      }
      testNumber++;
      totalTests++;
    }
  }else if(argc==2){
      testNumber = atoi(argv[1])-1; // Used for indexing into array of function pointers
      printf("========unitTest %d========\n",testNumber+1);
      if(1==unitTests[testNumber](1)){
        printf("passed test\n");
        testsPassed++;	
      }else{
        printf("failed test, missing functionality, or incorrect test\n");
      }
      totalTests++;
  }else{
    printf("Usage: ./bin/driver or ./bin/driver 1 or ./bin/driver 2 etc.\n");
    return EXIT_FAILURE;
  }

  printf("%d of %d tests passed\n",testsPassed,totalTests);

  return 0;
}

