(In a brief sentence or two)

1. What do you notice that is different about the functions and how they are named? (*Hint* search for foo)? Do a little bit of research in your answer and write what the meaning is of the c++ name?
	- In the C object file, the function appears as a symbol 'foo', but the C++ one appears as `_Z3fooii`. This `_Z3fooii` encodes the following: "_Z" is a C++ mangled symbol, "3foo" is foo with length 3, and ii is for the two int parameters. Since C does not support function overloading, its symbol names don't get this special encoding and it still appears as `foo`.
2. How many add_generic functions are there? What is your best guess for what the compiler is doing behind the scenes to implement the 'templating' feature?
	- There are 4 `add_generic` functions. I'm guessing the compiler generates a seperate function body for each of `int`, `float`, `long`, and `bool`.
3. What does alloca do that is different than malloc?
	- `alloca` allocates memory on the stack that is automatically freed when the function returns, whereas malloc allocates memory on the heap that must freed manually.
4. How would you add a 'member function' or 'method' to your 'Person' struct? Describe or show an example below.
	- You would pass the pointer to the person "object" (actually just the pointer that points to the person variable) and other params and then modify the person "object" through dereferencing the pointer. Refer to the example below:
	
	bool Person_IsAdult(Person *p) {
		if (p->age > 18) {
			return true;
		}
		return false;
	}

