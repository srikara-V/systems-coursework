mod lex;
use lex::Lexer;

mod emit;
use emit::Emitter;

mod parse;
use parse::Parser;

use std::env;
use std::fs;

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() != 2 {
        eprintln!("Error: Compiler needs source file as argument.");
        std::process::exit(1);
    }

    let filename = &args[1];
    let source = fs::read_to_string(filename)
        .unwrap_or_else(|e| {
            panic!("Error: Could not read file '{}': {}", filename, e);
        });

    let lexer = Lexer::new(source);
    let output_path = format!("{}.c", filename);
    let emitter = Emitter::new(output_path);
    let mut parser = Parser::new(lexer, emitter);

    parser.program();
    parser.emitter.write_to_file();
    println!("Compile completed.");
}
