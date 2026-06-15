# Introduction

For this portion of the PSET, we will be reviewing a few programming concepts in C to again get you thinking about how programs are structured and how memory works. We will also review some programming topics that may help you on the later parts of the PSET.

# Resources to help

Provided below are a list of curated resources to help you complete the task(s) below. Consult them (read them, or do ctrl+f for keywords) if you get stuck.

| Resources Links                         | Description                       |
| --------------------------------------------------  | --------------------------------- |
| [Your Seventh Day in C (Pointer are not arrays, and 2D arrays) - Crash Course in C Programming](https://www.youtube.com/watch?v=DGxojWXFIGM&list=PLvv0ScY6vfd8M-Mi_Vyrg7KgISTW3Sklt&index=7) | The main takeaway here is that arrays decay to pointers (and lose their size information) | 
| [Your Ninth Day in C (Object Oriented Programming in C) - Crash Course in C Programming](https://www.youtube.com/watch?v=cR2QFQbssa0) | This tutorial also shows Object Oriented C with member functions for your struct | 

Note: At this point, I forget if I apologized already that (Prof. Shah) is in many of these videos -- sorry, they were fun to make! [Jacob Sorber](https://www.youtube.com/@JacobSorber) also has a nice YouTube channel if you prefer a different voice/perspective on systems topics for supplementing these write-ups.

# A small diversion regarding symbol names 

## C++

In this course we have not yet used C++ and are likely to limit our use. However, C++ adds many additional features to the C programming language like [function overloading](https://en.wikipedia.org/wiki/Function_overloading) (i.e. the ability to create two or more functions with the same name). In C code, if we name two functions the same thing, the compiler will complain. In C code, note that the compiler (and potentially the linker) will otherwise complain if 'names' of functions or types are the same -- because that will result in ambiguity. So how do languages implement this feature to allow for similarly named functions but with different function signatures?

Note: A 'function signature' is the combination of the name of the function and the types of the arguments.

### Example 1

1. Compile the program below with g++ and the `-g` with `g++ -g -c hello_cpp.cpp`.  This time we are using the gnu c++ compiler instead of the C compiler. 
2. Run `objdump -t hello_cpp.o` 
3. Repeat the same experiment, but this time compile the below source with `gcc -g -c hello_c.c` and run `objdump -t hello_c.o`.


```cpp
// filename: hello_cpp.cpp
// compile with: g++ -g -c hello_cpp.cpp
// Investigate with:  objdump -t hello_cpp.o 
int foo(int a, int b){
	return a+b;
}

int main(){

	foo(1,2);	

	return 0;
}
```

```c
// filename: hello_c.c
// compile with: gcc -g -c hello_c.c
// Investigate with:  objdump -t hello_c.o 
int foo(int a, int b){
	return a+b;
}

int main(){

	foo(1,2);	

	return 0;
}
```

**Answer** the first question in [exercises.md](./exercises.md)

### Example 2

Languages like C++, D, Java, Rust, and many others have implemented a feature called templates (or generics) as well. This allows us to write one version of a function and reuse it with many different data types. Take a look at the code below and try to run it. Then carefully run the same experiment previously investigating with objdump.

```c
// filename: generic.cpp
// compile with: g++ -g -c generic.cpp
// investigate with: objdump -t generic.o

template <class Datatype>
double add_generic(Datatype a, Datatype b){
	return a+b;
}

int main(){
    
    add_generic(1,1);
    add_generic(2.0f,2.0f);
    add_generic(3L,3L);
    add_generic(false,true);

    return 0;
}
```

**Answer** the second question in [exercises.md](./exercises.md)

## A second reminder - Pointers and memory

### malloc and related functions

We are going to learn about several physical types of memory that exist (hard-drive, DRAM, SRAM, etc.) in this course later on. We will also learn about several types of memory in a program (static, global, heap, read-only, etc.) throughout the course. What I want to do now is a quick refresher on some of the memory allocation functions. Two that I think are underrated, or perhaps underutilized are 'calloc' and 'realloc'. Most often, we learn about 'malloc' and 'free' which is important, but calloc and realloc are also very useful (and then there's also alloca which is related to directly allocating on the stack...anyway, let's look at at an example).

**Please read** through and try the [memory.c](./memory.c) example. 

**Answer** the third question in [exercises.md](./exercises.md)

### Pointers and References

C is a simple language. Remember, everything in C is 'pass-by-value'. We will later see the connection to assembly code, that this is effectively what the computer does. It either copies values, or accesses memory addresses. With that in mind however, I want to show/remind you of a few important concepts to keep in mind in C that will help you in this semester. Note: These same concepts apply directly to languages like C++, D, Rust, etc.

#### Concepts -- Object-Oriented C, and pointers for mutation in functions

C does not come with object-oriented capabilities like a 'class' type that may be familiar in Python or Java. However, you can emulate objects.

**Please read** through and try the [person.c](./person.c) example. 

**Answer** the fourth question in [exercises.md](./exercises.md)

Observe in the [person.c](./person.c) code above, that C also lacks other features like 'namespaces' or 'packages' to separate out the term 'constructor'. For this reason, you may see in instructor provided code the form 'Package_Type_Action' for the naming scheme. So even better, we may name this function 'Examples_person_constructor' to avoid naming collisions (and again, recall from the start of this part about how C++ (and other languages) otherwise help us avoid naming collisions).

Note: Something that can be helpful, is to remember `&` for 'address-of' a symbol(function or variable). `&` and `*` (dereference) somewhat cancel each other out if it's helpful for you to think of it in that manner when working with the Person_Constructor in the example.

#### Hey, what's with 'typedef struct' everywhere?

It may help to see what is going on in one line in regards to the 'typedef' keyword. It was confusing to me, so I've provided some examples so that you can see that 'typedef' allows us to provide a different name for a type. Often this is used with 'structs' to otherwise avoid having to declare a type with 'struct'. Provided below is an example to help you understand typedef.

```c
typedef unsigned int uint; // Now I can use 'uint' everywhere where I mean 'unsigned int'
typedef struct Person{	int id;	int age; }Person; // Now I can use 'Person' instead of 'struct Person' everywhere.
```

# Submission/Deliverables

### Submission

- Commit all of your files to github, including any additional files you create.
- Do not commit any binary files unless told to do so.
- Do not commit any 'data' files generated when executing a binary.

### Deliverables

- Make sure to git add/commit/push your changes to [exercises.md](./exercises.md) with your answers and make sure to commit this file.

# F.A.Q. (Instructor Anticipated Questions)

1. Q: What about a `***` parameter like `Person(Person*** people) { ... }`
	- A: Yup, that's possible. Basically you can think of that as a pointer to a `Person**` -- i.e. we can change what the pointer we pass in through 'people' is pointing to.
2. Q: Why did I learn GDB in the first part?
	- A: It will become really helpful when you print a value in a function and see `0x0` for the value. That means that memory is not initialized :)
3. Q: I'm on Mac and cannot use objdump.
	- A: You should be using some linux system. I believe mac has 'otool' which is similar, and windows probably has similar tools. But anyways, you should run on the zoo, or a linux based virtual box (or Windows Subsystem for Linux).

## Going Further (Optional Notes)

(An optional task that will reinforce your learning throughout the semester)

- You can further investigate [Name Mangling](https://en.wikipedia.org/wiki/Name_mangling)
- You can further investigate how to use various tools in C to emulate (or rather, build from scratch) object-oriented features of languages you may have otherwise used.
	- Enums and unions are effectively a type-unsafe way of doing polymorphism in C. The preprocessor in C can also be used with Macros to write generic code as well.
	- All that said, advances in compilers and programming languages have been very beneficial!


