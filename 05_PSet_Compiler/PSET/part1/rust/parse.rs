use crate::lex::{Lexer, Token, TokenKind};
use crate::emit::Emitter;

use std::collections::HashSet;

pub struct Parser {
    lexer: Lexer,
    pub emitter: Emitter,
    current_token: Token,
    peek_token: Token,

    symbols: HashSet<String>,
    labels_declared: HashSet<String>,
    labels_gotoed: HashSet<String>
}

impl Parser {
    pub fn new(lexer: Lexer, emitter: Emitter) -> Self {
        let mut parser = Parser {
            lexer,
            emitter,
            current_token: Token::new(String::new(), TokenKind::EOF),
            peek_token: Token::new(String::new(), TokenKind::EOF),
            symbols: HashSet::new(),
            labels_declared: HashSet::new(),
            labels_gotoed: HashSet::new()
        };

        parser.next_token();
        parser.next_token();

        parser
    }

    // Return true if the current token matches
    pub fn check_token(&self, kind: TokenKind) -> bool {
        return self.current_token.token_kind == kind;
    }

    // Try to match current token (or error); advance the current token
    pub fn match_token(&mut self, kind: TokenKind) {
        if !self.check_token(kind) {
            self.abort(format!("Expected token {:?}, got {:?}", kind, self.current_token.token_kind));
        }
        self.next_token();
    }

    // Advance the current token
    pub fn next_token(&mut self) {
        self.current_token = std::mem::replace(&mut self.peek_token, self.lexer.get_token());
    }

    pub fn abort(&self, message: String) -> ! {
        panic!("{}", message);
    }

    pub fn program(&mut self) {
        println!("PROGRAM");
        self.emitter.header_line("#include <stdio.h>");
        self.emitter.header_line("int main(void) {");

        while self.check_token(TokenKind::SEMICOLON) {
            self.next_token();
        }

        while !self.check_token(TokenKind::EOF) {
            self.statement();
        }

        self.emitter.emit_line("return 0;");
        self.emitter.emit_line("}");

        for label in &self.labels_gotoed {
            if !self.labels_declared.contains(label) {
                self.abort(format!("Label '{}' used but not declared", label));
            }
        }
    }

    fn statement(&mut self) {

        if self.check_token(TokenKind::PRINT) {
            println!("STATEMENT-PRINT");
            self.next_token();

            if self.check_token(TokenKind::STRING) {
                self.emitter.emit_line(&format!("printf(\"{}\\n\");", self.current_token.text));
                self.next_token();
            } else {
                self.emitter.emit("printf(\"%d\\n\", (int)(");
                self.expression();
                self.emitter.emit_line("));");
            }
        }

        else if self.check_token(TokenKind::IF) {
            println!("STATEMENT-IF");
            self.next_token();
            self.emitter.emit("if (");
            self.comparison();

            self.match_token(TokenKind::THEN);
            self.nl();
            self.emitter.emit_line(") {");

            while !self.check_token(TokenKind::ENDIF) {
                self.statement();
            }

            self.match_token(TokenKind::ENDIF);
            self.emitter.emit_line("}");
        }

        else if self.check_token(TokenKind::WHILE) {
            println!("STATEMENT-WHILE");
            self.next_token();
            self.emitter.emit("while (");
            self.comparison();

            self.match_token(TokenKind::REPEAT);
            self.nl();
            self.emitter.emit_line(") {");

            while !self.check_token(TokenKind::ENDWHILE) {
                self.statement();
            }

            self.match_token(TokenKind::ENDWHILE);
            self.emitter.emit_line("}");
        }

        else if self.check_token(TokenKind::LABEL) {
            println!("STATEMENT-LABEL");
            self.next_token();

            if self.current_token.token_kind == TokenKind::IDENT {
                let label_name = self.current_token.text.clone();
                if self.labels_declared.contains(&label_name) {
                    self.abort(format!("Label '{}' already declared", label_name));
                }
                self.labels_declared.insert(label_name.clone());
                self.emitter.emit_line(&format!("{}:", label_name));
            }

            self.match_token(TokenKind::IDENT);
        }

        else if self.check_token(TokenKind::GOTO) {
            println!("STATEMENT-GOTO");
            self.next_token();
            self.labels_gotoed.insert(self.current_token.text.clone());
            self.emitter.emit_line(&format!("goto {};", self.current_token.text));
            self.match_token(TokenKind::IDENT);
        }

        else if self.check_token(TokenKind::INPUT) {
            println!("STATEMENT-INPUT");
            self.next_token();

            if !self.symbols.contains(&self.current_token.text) {
                self.symbols.insert(self.current_token.text.clone());
                self.emitter.header_line(&format!("float {};", self.current_token.text));
            }

            self.emitter.emit_line(&format!("if (0 == scanf(\"%f\", &{})) {{", self.current_token.text));
            self.emitter.emit_line(&format!("{} = 0;", self.current_token.text));
            self.emitter.emit_line("scanf(\"%*s\");");
            self.emitter.emit_line("}");
            self.match_token(TokenKind::IDENT);
        }

        else if self.check_token(TokenKind::LET) {
            println!("STATEMENT-LET");
            self.next_token();

            if !self.symbols.contains(&self.current_token.text) {
                self.symbols.insert(self.current_token.text.clone());
                self.emitter.header_line(&format!("float {};", self.current_token.text));
            }

            self.emitter.emit(&format!("{} = ", self.current_token.text));
            self.match_token(TokenKind::IDENT);
            self.match_token(TokenKind::EQ);

            self.expression();
            self.emitter.emit_line(";");
        }

        else {
            self.abort(format!("Invalid statement at '{}'", self.current_token.text));
        }

        self.nl();
    }

    fn nl(&mut self) {
        println!("SEMICOLON");

        self.match_token(TokenKind::SEMICOLON);
        while self.check_token(TokenKind::SEMICOLON) {
            self.next_token();
        }
    }
    
    fn expression(&mut self) {
        println!("EXPRESSION");

        self.term();
        while self.check_token(TokenKind::PLUS) || self.check_token(TokenKind::MINUS) {
            self.emitter.emit(self.current_token.text.as_str());
            self.next_token();
            self.term();
        }
    }

    fn comparison(&mut self) {
        println!("COMPARISON");

        self.expression();
        if self.is_comparison_operator() {
            self.emitter.emit(self.current_token.text.as_str());
            self.next_token();
            self.expression();

        } else {
            self.abort(format!("Expected comparison operator at '{}'", self.current_token.text));
        }

        while self.is_comparison_operator() {
            self.emitter.emit(self.current_token.text.as_str());
            self.next_token();
            self.expression();
        }
    }

    fn is_comparison_operator(&self) -> bool {
        return self.check_token(TokenKind::GT) ||
               self.check_token(TokenKind::GTEQ) ||
               self.check_token(TokenKind::LT) ||
               self.check_token(TokenKind::LTEQ) ||
               self.check_token(TokenKind::EQEQ) ||
               self.check_token(TokenKind::NOTEQ);
    }

    fn term(&mut self) {
        println!("TERM");

        self.unary();
        while self.check_token(TokenKind::ASTERISK) || self.check_token(TokenKind::SLASH) {
            self.emitter.emit(self.current_token.text.as_str());
            self.next_token();
            self.unary();
        }
    }

    fn unary(&mut self) {
        println!("UNARY");

        if self.check_token(TokenKind::PLUS) || self.check_token(TokenKind::MINUS) {
            self.emitter.emit(self.current_token.text.as_str());
            self.next_token();
        }
        self.primary();
    }

    fn primary(&mut self) {
        println!("PRIMARY ({})", self.current_token.text);

        if self.check_token(TokenKind::INTEGER) || self.check_token(TokenKind::STRING) {
            self.emitter.emit(self.current_token.text.as_str());
            self.next_token();
        } else if self.check_token(TokenKind::IDENT) {
            if !self.symbols.contains(&self.current_token.text) {
                self.abort(format!("Symbol '{}' not declared", self.current_token.text));
            }
            self.emitter.emit(self.current_token.text.as_str());
            self.next_token();
        } else {
            self.abort(format!("Unexpected token at '{}'", self.current_token.text));
        }
    }
}
