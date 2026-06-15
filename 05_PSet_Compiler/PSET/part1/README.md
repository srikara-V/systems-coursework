> "Mini Compiler"
>
> A small compiler

# Resources to help

Provided below are a list of curated resources to help you complete the task(s) below. Consult them (read them, or do ctrl+f for keywords) if you get stuck.

| Resources Links                         | Description                       |
| --------------------------------------------------  | --------------------------------- |
| https://austinhenley.com/blog/teenytinycompiler1.html | Teeny Tiny Compiler (lexer, parser, and code emitter) **Key Resource** |
| https://haqr.eu/tinycompiler/ | Tutorial on writing a tiny compiler in a weekend |

# Mini-Compiler

For this problem set we are going to be building a mini-compiler for a [BASIC](https://en.wikipedia.org/wiki/BASIC)-like programming language. We will be building a small yet functional programming language that can perform input and output, evaluate expressions, loop, and have conditional statements. Importantly, we will also be able to generate executable code from our language by transpiling to the C programming language. Our implementation of the compiler and language will use [recursive descent parsing](https://en.wikipedia.org/wiki/Recursive_descent_parser) to otherwise have functions that navigate the language grammar

Note:
- I **strongly suggest** you read the 'teenytinycompiler' parts 1-3 as you do this PSET. 
	- This resource may serve as a helpful guide for understanding and building out a compiler.

# Reference Compiler

For this PSET, I have provided a binary for my reference compiler in the [bin](./bin) directory. It may be helpful, as it was designed to show the output of the various stages of compilation for which you can compare against. I wrote the reference compiler in D. 

## Using the reference compiler

For this problem set, you will use the 'makefile' provided to otherwise build and run several test script files. The compiler will translate the scripts ('transpile') into C code, and then we will use GCC as our 'compiler backend' to assist in generating an actual binary executable file.

- `./bin/reference_compiler scripts/4.basic`
	- The following invokes the compiler and reads in the file `./scripts/4.basic`.
	- `./scripts/4.basic` will get translated into `./scripts/4.basic.c`
- We can then compile the .c file from our compiler with:
	- `gcc ./scripts/4.basic.c -o ./bin/4basic`
- `make clean` will clean up any generated c files and binaries otherwise
	- Note: It is okay to have the 'reference_compiler' binary in your repository.
- **Try as an exercise** to run the reference compiler (you may need to use chmod to give yourself executable permissions) with the script as instructed above.

# Compiler Requirements

- [ ] Your compiler will take in exactly '1' .basic file as an argument, and translate it into a file with the same name, with a .c suffix.
	- You can run the reference_compiler to observe this behavior.
- [ ] We must be able to run your program using the makefile.
	- We will run exactly in this order to grade your PSET:
	- `make dlang` or `make rustbuild` or `make cppbuild`
	- `make compileall`
	- `make runall`
- [ ] You **may not** import dependencies such as compiler compilers (e.g. flex/bison) or other large packages -- there should not be need to.
	- For C++ the STL standard library (e.g. `#include <string>, #include <vector>, etc.`) is sufficient.
	- For D, the standard library (e.g. import std;) is sufficient
	- For Rust, the std library should be sufficient.

# Language Grammar

When writing a programming language we do the 'design' part in the language grammar. This then serves as a specification for compiler writers to implement. Below is our grammar which we will use as a specification to build a compiler.

```
program 		::= {statement}
statement 		::= "print" 	(expression | string) semicolon 
					| "if" 		comparison "then" {statement} "endif" 
					| "while" 	comparison "repeat" {statement} "endwhile" 
					| "label" 	identifier semicolon
					| "goto" 	identifier semicolon
					| "let" 	identifier "=" expression semicolon
					| "input" 	identifier semicolon
comparison 		::= expression (("==" | "!=" | ">" | ">=" | "<" | "<=") expression)+
expression 		::= term {( "-" | "+" ) term}
term 			::= unary {( "/" | "*" ) unary}
unary 			::= ["+" | "-"] primary
primary 		::= integer | identifier

- Grammar Notation Notes:
- {}'s mean we can have 0 or more (e.g. we can have 0 or more statements in a program)
- ()+ mean we can have 1 or more
- | means 'or'
- [] means one or the other (e.g. ["+" | "-"] means plus or minus)
```

Note: My provided grammar is not the same as the teenytiny compiler, there are a few changes:
- I don't use new line (nl), I instead added in semicolons so that whitespace is not important in the language.
- I explicitly mark the 'primary' as 'integer' instead of 'number'
- My language is in lowercase to make it easier to type.

# Task 1 - Lexer

The first stage of the frontend of a compiler is to break a stream of text (i.e. a source file) into individual tokens. Tokens are broken up based on the grammar. As an example, you can see how the following program gets broken down into tokens.

```d
============== Preparing Compilation =============
args: ["./bin/reference_compiler", "./scripts/4.basic"]
======== Input Code ==========
print "simple if-statement";
if 3 > 2 then
	print "3 > 2";
endif
print "the end";

======== Tokens ==========
Token("print", "PRINT")
Token("simple if-statement", "STRING")
Token(";", "SEMICOLON")
Token("if", "IF")
Token("3", "INTEGER")
Token(">", "COMP")
Token("2", "INTEGER")
Token("then", "THEN")
Token("print", "PRINT")
Token("3 > 2", "STRING")
Token(";", "SEMICOLON")
Token("endif", "ENDIF")
Token("print", "PRINT")
Token("the end", "STRING")
Token(";", "SEMICOLON")
```

Observe from the reference compiler, that I have a 'token type'. Depending on your programming language (C++, D, or Rust), it may look something like this:

```d
struct Token{
	string value;
	string token_type;
}
```

The pattern for otherwise determining how to find a token revolves around the idea of a 'state machine'. I found this particular reading: https://haqr.eu/tinycompiler/lexer/ useful on building a lexer and otherwise understanding the idea of a state machine. You can find my list of tokens here.

```d
// Keywords map with the 'symbol' and 'token type'
enum keywords = ["print":"PRINT",
                "if":"IF",
                "then":"THEN",
                "endif":"ENDIF",
                "let":"LET",
                "input":"INPUT",
                "while":"WHILE",
                "repeat":"REPEAT",
                "endwhile":"ENDWHILE",
                "goto":"GOTO",
                "label":"LABEL",
                ];

enum two_char = [ "==":"COMP",
                  "!=":"COMP",
                  "<=":"COMP", 
                  ">=":"COMP", 
				];

enum one_char = [ "=":"ASSIGN",
                  "<":"COMP", 
                  ">":"COMP", 
                  "!":"NOT", 
                  "+":"PLUS", 
                  "-":"MINUS", 
                  "/":"DIVIDE", 
                  "*":"TIMES", 
                  ";":"SEMICOLON", 
            ];
```

Regarding the implementation of my own lexer in the reference compiler, it literally is just one large function (about 80 lines of code) that works as a state machine. Ensuring that your lexer works is very important before moving onto the parser.

I suggest you read both the [teeny compiler part 1](https://austinhenley.com/blog/teenytinycompiler1.html) resource, and https://haqr.eu/tinycompiler/lexer/ prior to starting to code.

# Task 2 - Parser 

I would recommend reading along the [teeny compile part 2](https://austinhenley.com/blog/teenytinycompiler2.html) resource while completing this section as well (You may have to read along some parts, implement a little bit, and the continue reading).

As already mentioned, the parser is based on the language grammar. When I implemented the reference_compiler, I always had open next to me (or you could otherwise print out) the language grammar to guide me.

Regarding the implementation of a parser:
- The parser reads in a stream of tokens.
- The parser's job is to make sure we have a valid stream of tokens
- A 'recursive descent parser' is literally just moving from one function to the other.
	- If we don't have a 'case statement' or 'if-statement' that handles the next expected token, we omit an error.

Provided below is an idea of how I structured my parser and some of the functions that I found handy.One of the main takeaway otherwise is to observe the function names that match non-terminal symbols in the grammar. As a helpful way to debug, my non-terminal symbol functions (e.g. statement, primary, etc.) print out when they are entered. In each function as well, I use `TokenError(...)` to provide context of where an illegal token otherwise shows up. You may also print out each rule if you find that helpful, or even do more fancy indentation if it helps you visualize the program.

```d
struct Parser{
	token[] tokens;
	size_t 	currenttoken =0; 
	emitter e;

	// constructor
	this(token[] t)
	
	// increments counter for the next token
	void getnexttoken()

	// checks if the current token is the expected token 
	bool checkcurrenttokentype(typeof(token.token_type) type)

	// looks at the current token, but does not increment the token.
	token peektoken()
	// looks at the text of the current token
	string peektokentext()

	// entry point into doing the 'parsing work'
	void parse()

	// statement has several cases that we handle.
	void statement()
	void comparison()
	void expression()
	void term()
	void unary()
	void primary()

	// checks if we have a semicolon, and then advances to the next token after
	void semicolon()

	void tokenerror(string context){
		writeln(context,": unknown token in grammar",tokens[currenttoken]);
		// provide a *hint* if program is longer than 3 tokens
		if(currenttoken-2 < tokens.length){
			writeln("  error around: ",tokens[currenttoken-2].value," ", tokens[currenttoken-1].value," ",tokens[currenttoken].value);
		}
		exit(1);
	}

}

```

# Task 3 - Code Emitter 

The code emitter is quite fun, and again you should build it up slowly while reading the [teeny compiler part 3](https://austinhenley.com/blog/teenytinycompiler3.html). The good news is, if you get your parser working, the code emitter is relatively straightforward. You will be adding to your parser an 'emitter' to write out C code that we can compile.

> Note: If we had created a 'tree' from our parser (emitting a 'node' each time we parsed a token in our language), we could have another step to generate and emit an intermediate representation from our an abstract syntax tree data structure. We are omitting this for simplicity, but you may otherwise do something like this in a full compilers course.

My emitter looks something like this:

```d
struct Emitter{
	string[] 		headers;
	string[string] 	symbols; // Keeps track of all symbols
	string code;	// Final string of codde

	// Add code
	void Add(string s)
	// Add a line of code
	void AddLine(string s)
	void AddHeader(string h)

	// Creates a string form the headers and code
	string toString()

	void WriteToFile(string filename)
}
```


# Strategies and Tips

- You should not just look at my code and fill in the blanks -- that is not why I provided my code.
	- I am providing it to otherwise provide some guidance, and otherwise help break the problem down. I think the teeny compiler series of articles is quite nice to learn from.
- If you break this PSET up into pieces, it is not that many lines of code necessarily.
	- My lexer in D Lang is about 100 lines of code.
	- My Parser is around 250 lines of code.
	- My code emitter (which is also mixed with some of the parser) is around 40-50 lines of code.
- This is a PSET where you will get yourself into trouble if you do not test frequently what you are doing.
	- This will be a good PSET to exercise your discipline, and otherwise understand that you need to build up your compiler slowly. I implemented enough in my lexer to lex `print "hello world";` prior to moving on. I did the same thing with my parser, first making sure I could parse be build up the tools slowly.
    - Write the lexer first, slowly build it up.
    - Then write the parser, slowly build it up.
		- Similarly, I made sure I could 'parse' `print "hello world";`, and then I progressively tried more complicated scripts with each thing I added from the grammar.
    - Then work on emitting code
- You should emit 'print' statements while doing this to help yourself understand how you are processing text.
- Regarding extra features:
	- You can add in any error handling that you like that helps you debug and build out the compiler.
	- You can add extra language features if you like, but we will be grading you based on the scripts provided.

## Limitations of our language

- Our language does not do too much error reporting. You may otherwise add your own error reporting if you find it useful, or otherwise want to provide a better user experience.
	- I wrote a function like this for example that helped me when debugging:
	```d
		void TokenError(string context){
			writeln(context,": Unknown token in grammar",tokens[currentToken]);
			// Provide a *hint* if program is longer than 3 tokens
			if(currentToken-2 < tokens.length){
				writeln("  Error Around: ",tokens[currentToken-2].value," ", tokens[currentToken-1].value," ",tokens[currentToken].value);
			}
			exit(1);
		}
	```
 	- There are errors for instance regarding the ability to declare multiple variables of the same name. You are welcome to define your own symbol table if you'd like to report these errors.
- Our language is otherwise missing many modern day language features, but that is okay -- take a full compilers course to add more features.

# Submission/Deliverables

### Submission

- Commit all of your files to github, including any additional files you create.
- Do not commit any binary files unless told to do so.
- Do not commit any 'data' files generated when executing a binary.

### Deliverables

- A working compiler that successfully compiles and generates c code for the provided test cases.
	- We will use the GCC compiler to verify the behavior.
   	- You do not need to commit the .c files produced by the compiler (but we will be lenient and not deduct points if you accidently do for this portion of the PSET).

# F.A.Q. (Instructor Anticipated Questions)

1. Q: Can I add more examples to the scripts folder?
	- A: Yes, but we will not run them.
2. Q: Can I write my compiler in Python? 
	- A: No
3. Q: Can I use some language other than C, C++, Rust, or D?
    - A: No
4. Q: Can I write myself a helper function to do something that you did not explicitly state?
    - A: Yes, of course!
5. Q: You said in lecture the frontends job was to emit an intermediate representation, usually in the shape of a tree, but we did not really do that. Why?
    - A: Fast code generation is the answer, since we know our target language is simply 'C'. Other compilers do this and generate straight machine code skipping the in-memory representation to speed up compilation times significantly, but otherwise sacrifice optimizations. See 'tcc' as an example: https://www.youtube.com/watch?v=k1vNnKsXKb8
6. Q: Can I add more features to my compiler?
	- A: Sure! Please let us know in the readme if you do. However, the expectation is that you can match the reference_compiler's output for the provided scripts.
7. Q: A transpiler is not a real compiler -- why did we not translate to Assembly?
	- A: A transpiler is indeed a real tool that uses compiler technology, and follows the same stages of the compilation pipeline. It's important to recognize the value of otherwise understanding compilers. If we had wanted to target assembly or LLVM IR, we certainly could change our emitter to emit assembly code (We could do this by generating an AST, or otherwise still using our recursive descent parser otherwise).
	- A: A famous transpiler named 'hiphop' was used to convert php to C++ at facebook many years ago.
8. Q: I found a bug!
	- A: Please report it.
9. Q: I was able to omit a semicolon somewhere, even though my code still works and generates a working program -- is this okay?
    - A: As long as it passes the test cases. Technically this is an error, but it's an exercise in robustness I suppose if your compiler still works.
10. Q: Do I have to output the tokens like in the reference compiler?
    - A: No
11. Q: Do I have to format my C code generated in a specific way?
    - A: No
12. Q: The reference compiler is not in my folder -- what happened?
    - A: It's possible that you have a .gitignore file that removed the binary. Please just post on piazza and we can share the reference compiler with you which will run on linux systems.

# Going Further

(Optional) 

- Try adding 'floats'
- Try adding compound conditional statements (e.g. &&, ||)
- Try adding parenthesis 
- Try adding a symbol table
- Try adding functions.
- Try adding structures (or records)
- Try generating an AST while parsing and visualizing the data structure as a DOT file.
- ...okay, might as well take compilers course if this is exciting to you :)
