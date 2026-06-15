// @filename: person.c
// compile and run with: gcc -g person.c -o prog && ./prog
#include <stdio.h>
#include <stdlib.h>

// A new 'type'
typedef struct Person{
	int id;
	int age;
}Person;

// Effectively a 'constructor' in the C programming language
// to create a new chunk of memory storing 'Person'.
// In other languages we may call this a 'member function' or 'method'
// otherwise. The first parameter represents a 'self' or 'this' paramater
// in other languages.
int Person_constructor(Person** p, int id, int age){
	// Allocate a person
	Person* temp = (Person*)malloc(sizeof(Person)*1); 

	// Initialize what we'd call 'member variables'
	temp->id = id;
	temp->age = age;

	// Update our pointer before leaving the function.
	*p = temp;

	return 1;	// '1' in this case may indicate 'no errors'
}

// 'Member Function' or 'Method'
// Why only 1 '*' this time? i
// Well, because the pointer is being copied
// which stores the underlying address of the fields (id,age)
// that we are updating -- thus this works.
//
// In Person_constructor, we want to change the underlying
// pointer that we are pointing too -- thus the two '**' signs.
// This will feel a little strange, but it's a 'C-style' thing
// that you will see where 'output parameters' are used.
// Often then, the design is to have the return value of a 
// function be some integer representing an error code if 
// something otherwise went wrong.
int Person_SetAge(Person* p, int age){
	p->age = age;
}

// Destructor
int Person_Free(Person* p){
	free(p);
}

int main(){

	Person* mike = NULL;
	Person_constructor(&mike,500,9999);

	printf("mike constructed: %d %d\n",mike->id,mike->age);

	Person_SetAge(mike,1000);
	printf("mike after: %d %d\n",mike->id,mike->age);

	Person_Free(mike);

	return 0;
}
