# Dynamic String

We have already discussed that C has no built-in string type. However -- nothing stops us from building our own string type!

# Resources to help

Provided below are a list of curated resources to help you complete the task(s) below. Consult them (read them, or do ctrl+f for keywords) if you get stuck.

| Resources Links                         | Description                       |
| --------------------------------------------------  | --------------------------------- |
| [D Programming Language Slices](https://dlang.org/articles/d-array-article.html) | D's approach to string slicing |
| [Rust Slice Type](https://doc.rust-lang.org/book/ch04-03-slices.html) | Slices |

# Task - Implement dynamic string

For this portion of the PSET we are going to be implementing a string type. We will call it `dynamicstring` because it will be resizable. To the client of our type, all they need to know is that the dynamicstring is otherwise heap allocated, and must be freed when we are done with it.

## dynamic string (Your Task - Graded)

There are several ways we could implement a string type. For this PSET I have committed us to this design below found in [./include/dynamicstring.h](./include/dynamicstring.h).

```c
typedef struct dynamicstring{
	char* buf;  // 'buf' short for 'buffer'
				// Holds the individual characters of the string.
	size_t capacity; // How 'big' the buffer is, including the '\0' character
	size_t length;   // The length of the string, NOT including the '\0' character
}dynamicstring_t;

```

**Your task** will be to implement the functions in [./src/dynamicstring.c](./src/dynamicstring.c)

## Some design notes

- In both the dynamicstring.c and dynamicstring.h file we are going to avoid as many dependencies as possible.
	- Generally, it is acceptable to use things like malloc, calloc, realloc, etc. in the C library.
	- However, we require that you do not use any `<string.h>` functions.
		- We do not want to create any dependency otherwise on C's string behavior.
	    - This can also make our code more portable the fewer dependencies that we have.
- You should read the dynamicstring.h comments otherwise to learn the implementation requirements of each related function.

### (Aside) What other design choices could we have made?

While not applicable to this PSET, there are a number of other interesting trade-offs we could have made in our implementation. For example:

- We could have stack allocated small strings
- We could have implemented an 'ownership' model to improve the performance of our 'slices' (i.e. avoid copies with slices)
- We could have reference counted our dynamic strings to have them automatically free when they are no longer used.
- We could have made our dynamicstring use `wchar_t` or perhaps make the type 'more generic' to support non-ASCII strings.

# Testing 

In order to test your implementation you can use: `make all`

`make all` will build all tests and run one test per process. This can be helpful to isolate failures on specific test cases. This is the recommended testing infrastructure to use for this PSET. You can otherwise run one test at a time with `./bin/driver 1` where '1' is the test number.

`make one` will execute and run tests one after the other within the same process when you are more confident that most of your tests are working. This can be useful when you otherwise want to check for memory leaks (or otherwise you can run with `valgrind ./bin/driver`).

Note: Generally, it is reasonable to expect for test cases that c-strings will be null-terminated and legal ASCII C-strings. They may vary however in size (from empty, to large comma separated string(csv) files that need to be split) however!

## Achievement Unlocked

After you complete this portion of the PSET, you have effectively unlocked the right to use 'dynamically sizing' containers and data structures in other languages -- you will thus understand how it works under the hood, so using higher level abstractions where you understand the trade-offs is acceptable in my book.

```d
// In D, all arrays (a string is a immutable(char[]) -- i.e. immutable character array) have a .ptr and .length field.
// 
string s;
s ~= "hello";
s ~= " world";
```

```rust
// https://doc.rust-lang.org/std/string/struct.String.html
let mut hello = String::from("Hello, ");

hello.push('w');
hello.push_str("orld!");
```

# Submission/Deliverables

### Submission

- Commit all of your files to github, including any additional files you create.
- Do not commit any binary files unless told to do so.
- Do not commit any 'data' files generated when executing a binary.

### Deliverables

- Make sure to git add/commit/push your implementation of dynamicstring.c. 
	- You should not have changed the header file function signatures or the dynamicstring_t type.
 	- You otherwise can create any helper files in  your dynamicstring.c file if you feel they are needed. 

# F.A.Q. (Instructor Anticipated Questions)

1. Q: Was capacity even really needed?
	- A: Sort of. I thought it was nice to have to ensure the length was separate than capacity to make querying the length trivial (strlen otherwise would have to be called on the underlying 'buf' field, but strlen similarly ignores the null terminator). The real advantage that capacity could be useful for is when resizing. Some data structures for example when they resize will over allocate. This will make future 'append' operations to the string O(1). You *could* decide if you want your 'SET' function to handle capacity different (if you set to a smaller string), but that's a design trade off up to you.
2. Q: Do I need to handle Unicode (`wchar_t`) types?
	- A: No, simply 'char' as the underlying type for ASCII characters if fine
3. Q: Hey, why did you do `dynamicstring_t` for the type? Isn't the `_t` suffix reserved for UNIX types?
	- A: I did break a convention here, but I tried to make up for it by naming my functions something reasonable. I also do personally like the `_t` convention so I know when I have a user-defined type regardless. When you work with (or start) a company someday, you should otherwise pay attention to the coding guidelines.
