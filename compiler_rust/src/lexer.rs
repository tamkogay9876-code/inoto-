use crate::token::{Token, TokenType};
use std::iter::Peekable;
use std::str::Chars;

pub struct Lexer {
    source: String,
    chars: Peekable<Chars<'static>>,
    line: usize,
    column: usize,
}

impl Lexer {
    pub fn new(source: String) -> Self {
        // Convert to 'static by leaking - in production you'd use a different approach
        let source_static: &'static str = Box::leak(source.into_boxed_str());
        Self {
            source: source_static.to_string(),
            chars: source_static.chars().peekable(),
            line: 1,
            column: 1,
        }
    }
    
    pub fn tokenize(&mut self) -> Vec<Token> {
        let mut tokens = Vec::new();
        
        while let Some(c) = self.chars.next() {
            match c {
                // Skip whitespace
                ' ' | '\t' | '\r' => {
                    self.column += 1;
                }
                '\n' => {
                    self.line += 1;
                    self.column = 1;
                }
                
                // Comments
                '/' => {
                    if let Some(&next) = self.chars.peek() {
                        match next {
                            '/' => {
                                // Single line comment
                                self.chars.next(); // consume '/'
                                while let Some(&c) = self.chars.peek() {
                                    if c == '\n' {
                                        break;
                                    }
                                    self.chars.next();
                                    self.column += 1;
                                }
                            }
                            '*' => {
                                // Multi-line comment
                                self.chars.next(); // consume '*'
                                while let Some(&c) = self.chars.peek() {
                                    if c == '*' {
                                        self.chars.next(); // consume '*'
                                        if let Some(&'/') = self.chars.peek() {
                                            self.chars.next(); // consume '/'
                                            break;
                                        }
                                    }
                                    if c == '\n' {
                                        self.line += 1;
                                        self.column = 1;
                                    } else {
                                        self.column += 1;
                                    }
                                    self.chars.next();
                                }
                            }
                            _ => {
                                tokens.push(Token::new(TokenType::Divide, "/".to_string(), self.line, self.column));
                                self.column += 1;
                            }
                        }
                    } else {
                        tokens.push(Token::new(TokenType::Divide, "/".to_string(), self.line, self.column));
                        self.column += 1;
                    }
                }
                
                // Operators and delimiters
                '+' => {
                    tokens.push(Token::new(TokenType::Plus, "+".to_string(), self.line, self.column));
                    self.column += 1;
                }
                '-' => {
                    if let Some(&'>') = self.chars.peek() {
                        self.chars.next();
                        tokens.push(Token::new(TokenType::Arrow, "->".to_string(), self.line, self.column));
                        self.column += 2;
                    } else {
                        tokens.push(Token::new(TokenType::Minus, "-".to_string(), self.line, self.column));
                        self.column += 1;
                    }
                }
                '*' => {
                    tokens.push(Token::new(TokenType::Multiply, "*".to_string(), self.line, self.column));
                    self.column += 1;
                }
                '%' => {
                    tokens.push(Token::new(TokenType::Modulo, "%".to_string(), self.line, self.column));
                    self.column += 1;
                }
                '=' => {
                    if let Some(&'=') = self.chars.peek() {
                        self.chars.next();
                        tokens.push(Token::new(TokenType::Equal, "==".to_string(), self.line, self.column));
                        self.column += 2;
                    } else {
                        tokens.push(Token::new(TokenType::Assign, "=".to_string(), self.line, self.column));
                        self.column += 1;
                    }
                }
                '!' => {
                    if let Some(&'=') = self.chars.peek() {
                        self.chars.next();
                        tokens.push(Token::new(TokenType::NotEqual, "!=".to_string(), self.line, self.column));
                        self.column += 2;
                    } else {
                        tokens.push(Token::new(TokenType::Not, "!".to_string(), self.line, self.column));
                        self.column += 1;
                    }
                }
                '<' => {
                    if let Some(&'=') = self.chars.peek() {
                        self.chars.next();
                        tokens.push(Token::new(TokenType::LessEqual, "<=".to_string(), self.line, self.column));
                        self.column += 2;
                    } else {
                        tokens.push(Token::new(TokenType::Less, "<".to_string(), self.line, self.column));
                        self.column += 1;
                    }
                }
                '>' => {
                    if let Some(&'=') = self.chars.peek() {
                        self.chars.next();
                        tokens.push(Token::new(TokenType::GreaterEqual, ">=".to_string(), self.line, self.column));
                        self.column += 2;
                    } else {
                        tokens.push(Token::new(TokenType::Greater, ">".to_string(), self.line, self.column));
                        self.column += 1;
                    }
                }
                '&' => {
                    if let Some(&'&') = self.chars.peek() {
                        self.chars.next();
                        tokens.push(Token::new(TokenType::And, "&&".to_string(), self.line, self.column));
                        self.column += 2;
                    }
                }
                '|' => {
                    if let Some(&'|') = self.chars.peek() {
                        self.chars.next();
                        tokens.push(Token::new(TokenType::Or, "||".to_string(), self.line, self.column));
                        self.column += 2;
                    }
                }
                '(' => {
                    tokens.push(Token::new(TokenType::LParen, "(".to_string(), self.line, self.column));
                    self.column += 1;
                }
                ')' => {
                    tokens.push(Token::new(TokenType::RParen, ")".to_string(), self.line, self.column));
                    self.column += 1;
                }
                '{' => {
                    tokens.push(Token::new(TokenType::LBrace, "{".to_string(), self.line, self.column));
                    self.column += 1;
                }
                '}' => {
                    tokens.push(Token::new(TokenType::RBrace, "}".to_string(), self.line, self.column));
                    self.column += 1;
                }
                '[' => {
                    tokens.push(Token::new(TokenType::LBracket, "[".to_string(), self.line, self.column));
                    self.column += 1;
                }
                ']' => {
                    tokens.push(Token::new(TokenType::RBracket, "]".to_string(), self.line, self.column));
                    self.column += 1;
                }
                ';' => {
                    tokens.push(Token::new(TokenType::Semicolon, ";".to_string(), self.line, self.column));
                    self.column += 1;
                }
                ',' => {
                    tokens.push(Token::new(TokenType::Comma, ",".to_string(), self.line, self.column));
                    self.column += 1;
                }
                ':' => {
                    tokens.push(Token::new(TokenType::Colon, ":".to_string(), self.line, self.column));
                    self.column += 1;
                }
                '.' => {
                    tokens.push(Token::new(TokenType::Dot, ".".to_string(), self.line, self.column));
                    self.column += 1;
                }
                
                // String literals
                '"' => {
                    let start_col = self.column;
                    let mut string_lit = String::new();
                    string_lit.push('"');
                    
                    while let Some(&c) = self.chars.peek() {
                        if c == '"' {
                            break;
                        }
                        if c == '\\' {
                            self.chars.next();
                            string_lit.push('\\');
                            if let Some(&escaped) = self.chars.peek() {
                                string_lit.push(escaped);
                                self.chars.next();
                            }
                        } else {
                            string_lit.push(c);
                            self.chars.next();
                        }
                        self.column += 1;
                    }
                    
                    if let Some('"') = self.chars.next() {
                        string_lit.push('"');
                        tokens.push(Token::new(TokenType::LiteralString, string_lit, self.line, start_col));
                        self.column += 1;
                    } else {
                        tokens.push(Token::new(TokenType::Unknown, "Unterminated string".to_string(), self.line, start_col));
                    }
                }
                
                // Character literals
                '\'' => {
                    let start_col = self.column;
                    let mut char_lit = String::new();
                    char_lit.push('\'');
                    
                    if let Some(&c) = self.chars.peek() {
                        if c == '\\' {
                            self.chars.next();
                            char_lit.push('\\');
                            if let Some(&escaped) = self.chars.peek() {
                                char_lit.push(escaped);
                                self.chars.next();
                            }
                        } else {
                            char_lit.push(c);
                            self.chars.next();
                        }
                    }
                    
                    if let Some('\'') = self.chars.next() {
                        char_lit.push('\'');
                        tokens.push(Token::new(TokenType::LiteralChar, char_lit, self.line, start_col));
                        self.column += 1;
                    } else {
                        tokens.push(Token::new(TokenType::Unknown, "Unterminated character".to_string(), self.line, start_col));
                    }
                }
                
                // Numbers and identifiers
                c if c.is_ascii_digit() => {
                    let start_col = self.column;
                    let mut number = String::new();
                    number.push(c);
                    let mut is_float = false;
                    
                    while let Some(&next) = self.chars.peek() {
                        if next.is_ascii_digit() {
                            number.push(next);
                            self.chars.next();
                            self.column += 1;
                        } else if next == '.' && !is_float {
                            is_float = true;
                            number.push(next);
                            self.chars.next();
                            self.column += 1;
                        } else {
                            break;
                        }
                    }
                    
                    let token_type = if is_float {
                        TokenType::LiteralFloat
                    } else {
                        TokenType::LiteralInt
                    };
                    
                    tokens.push(Token::new(token_type, number, self.line, start_col));
                }
                
                c if c.is_ascii_alphabetic() || c == '_' => {
                    let start_col = self.column;
                    let mut identifier = String::new();
                    identifier.push(c);
                    
                    while let Some(&next) = self.chars.peek() {
                        if next.is_ascii_alphanumeric() || next == '_' {
                            identifier.push(next);
                            self.chars.next();
                            self.column += 1;
                        } else {
                            break;
                        }
                    }
                    
                    let token_type = self.identifier_to_keyword(&identifier);
                    tokens.push(Token::new(token_type, identifier, self.line, start_col));
                }
                
                _ => {
                    tokens.push(Token::new(TokenType::Unknown, format!("Unknown character: {}", c), self.line, self.column));
                    self.column += 1;
                }
            }
        }
        
        tokens.push(Token::new(TokenType::EOF, "".to_string(), self.line, self.column));
        tokens
    }
    
    fn identifier_to_keyword(&self, identifier: &str) -> TokenType {
        match identifier {
            // Keywords
            "func" => TokenType::Func,
            "struct" => TokenType::Struct,
            "return" => TokenType::Return,
            "if" => TokenType::If,
            "else" => TokenType::Else,
            "for" => TokenType::For,
            "while" => TokenType::While,
            "use" => TokenType::Use,
            "hyper_pointer" => TokenType::HyperPointer,
            "const" => TokenType::Const,
            "true" => TokenType::True,
            "false" => TokenType::False,
            "null" => TokenType::Null,
            
            // Types
            "uint8" => TokenType::Uint8,
            "uint16" => TokenType::Uint16,
            "uint32" => TokenType::Uint32,
            "uint64" => TokenType::Uint64,
            "int8" => TokenType::Int8,
            "int16" => TokenType::Int16,
            "int32" => TokenType::Int32,
            "int64" => TokenType::Int64,
            "float32" => TokenType::Float32,
            "float64" => TokenType::Float64,
            "float" => TokenType::Float,
            "double" => TokenType::Double,
            "bool" => TokenType::Bool,
            "string" => TokenType::String,
            "void" => TokenType::Void,
            
            _ => TokenType::Identifier,
        }
    }
}