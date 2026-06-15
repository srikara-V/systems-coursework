
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum TokenKind {
    EOF,
    SEMICOLON,
    INTEGER,
    IDENT,
    STRING,

    LABEL,
    GOTO,
    PRINT,
    INPUT,
    LET,
    IF,
    THEN,
    ENDIF,
    WHILE,
    REPEAT,
    ENDWHILE,

    EQ,
    PLUS,
    MINUS,
    ASTERISK,
    SLASH,
    EQEQ,
    NOTEQ,
    LT,
    LTEQ,
    GT,
    GTEQ
}

pub struct Token {
    pub text: String,
    pub token_kind: TokenKind
}

impl Token {
    pub fn new(text: String, token_kind: TokenKind) -> Self {
        Token {
            text,
            token_kind
        }
    }
}

pub struct Lexer {
    pub source: String,
    pub current_char: char,
    pub current_pos: usize
}

impl Lexer {
    pub fn new(source: String) -> Self {
        let mut lexer = Lexer {
            source: source + "\n",
            current_char: '\0',
            current_pos: 0
        };

        if !lexer.source.is_empty() {
            lexer.current_char = lexer.source.chars().next().unwrap();
        }

        lexer
    }

    // Processes next character
    pub fn next_char(&mut self) {
        self.current_pos += 1;
        if self.current_pos >= self.source.len() {
            self.current_char = '\0';
        } else {
            self.current_char = self.source.chars().nth(self.current_pos).unwrap();
        }
    }

    // Return the lookahead character
    pub fn peek(&self) -> char {
        if self.current_pos + 1 >= self.source.len() {
            '\0'
        } else {
            self.source.chars().nth(self.current_pos + 1).unwrap()
        }
    }

    // Invalid token found, print error message and exit
    pub fn abort(&self, message: String) -> ! {
        panic!("Lexing error: {}", message);
    }

    // Skip whitespace characters (but leave newlines to act as separators)
    pub fn skip_whitespace(&mut self) {
        while self.current_char == ' ' ||
              self.current_char == '\t' ||
              self.current_char == '\r' {
            self.next_char();
        }
    }

    // Skip comments in the code
    pub fn skip_comment(&mut self) {
        if self.current_char == '#' {
            while self.current_char != '\n' {
                self.next_char();
            }
        }
    }

    // Return the next token
    pub fn get_token(&mut self) -> Token {
        self.skip_whitespace();
        while self.current_char == '#' {
            self.skip_comment();
            self.skip_whitespace();
        }

        match self.current_char {
            '\0' => {
                Token::new("\0".to_string(), TokenKind::EOF)
            }
            '\n' => {
                self.next_char();
                Token::new("\n".to_string(), TokenKind::SEMICOLON)
            }
            '+' => {
                self.next_char();
                Token::new("+".to_string(), TokenKind::PLUS)
            }
            '-' => {
                self.next_char();
                Token::new("-".to_string(), TokenKind::MINUS)
            }
            '*' => {
                self.next_char();
                Token::new("*".to_string(), TokenKind::ASTERISK)
            }
            '/' => {
                self.next_char();
                Token::new("/".to_string(), TokenKind::SLASH)
            }
            ';' => {
                self.next_char();
                Token::new(";".to_string(), TokenKind::SEMICOLON)
            }

            '>' => {
                if self.peek() == '=' {
                    self.next_char();
                    self.next_char();
                    Token::new(">=".to_string(), TokenKind::GTEQ)
                } else {
                    self.next_char();
                    Token::new(">".to_string(), TokenKind::GT)
                }
            }

            '<' => {
                if self.peek() == '=' {
                    self.next_char();
                    self.next_char();
                    Token::new("<=".to_string(), TokenKind::LTEQ)
                } else {
                    self.next_char();
                    Token::new("<".to_string(), TokenKind::LT)
                }
            }

            '=' => {
                if self.peek() == '=' {
                    self.next_char();
                    self.next_char();
                    Token::new("==".to_string(), TokenKind::EQEQ)
                } else {
                    self.next_char();
                    Token::new("=".to_string(), TokenKind::EQ)
                }
            }

            '!' => {
                if self.peek() == '=' {
                    self.next_char();
                    self.next_char();
                    Token::new("!=".to_string(), TokenKind::NOTEQ)
                } else {
                    self.abort("Expected !=, got !".to_string());
                }
            }

            '"' => {
                self.next_char(); // skip opening quote
                let mut s = String::new();
                while self.current_char != '"' {
                    if self.current_char == '\0' || self.current_char == '\n' {
                        self.abort("Unterminated string literal".to_string());
                    }
                    s.push(self.current_char);
                    self.next_char();
                }
                self.next_char(); // consume closing quote
                Token::new(s, TokenKind::STRING)
            }

            c if c.is_ascii_digit() => {
                let mut num = String::new();
                while self.current_char.is_ascii_digit() {
                    num.push(self.current_char);
                    self.next_char();
                }
                Token::new(num, TokenKind::INTEGER)
            }

            c if c.is_ascii_alphabetic() || c == '_' => {
                let mut ident = String::new();
                while self.current_char.is_ascii_alphanumeric() || self.current_char == '_' {
                    ident.push(self.current_char);
                    self.next_char();
                }

                let ident_lower = ident.to_ascii_lowercase();
                let kind = match ident_lower.as_str() {
                    "label" => TokenKind::LABEL,
                    "goto" => TokenKind::GOTO,
                    "print" => TokenKind::PRINT,
                    "input" => TokenKind::INPUT,
                    "let" => TokenKind::LET,
                    "if" => TokenKind::IF,
                    "then" => TokenKind::THEN,
                    "endif" => TokenKind::ENDIF,
                    "while" => TokenKind::WHILE,
                    "repeat" => TokenKind::REPEAT,
                    "endwhile" => TokenKind::ENDWHILE,
                    _ => TokenKind::IDENT,
                };

                Token::new(ident, kind)
            }

            _ => {
                self.abort(format!("Unknown token: {}", self.current_char));
            }
        }
    }
}
