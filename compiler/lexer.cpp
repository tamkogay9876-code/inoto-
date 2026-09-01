#include "lexer.h"
#include <stdexcept>
#include <unordered_map>

namespace inoto {

Lexer::Lexer(const std::string& src) 
    : source(src), position(0), line(1), column(1) {}

char Lexer::currentChar() const {
    if (isAtEnd()) return '\0';
    return source[position];
}

char Lexer::advance() {
    if (isAtEnd()) return '\0';
    char c = source[position++];
    if (c == '\n') {
        line++;
        column = 1;
    } else {
        column++;
    }
    return c;
}

char Lexer::peek(int offset) const {
    if (position + offset >= source.length()) return '\0';
    return source[position + offset];
}

bool Lexer::isAtEnd() const {
    return position >= source.length();
}

void Lexer::skipWhitespace() {
    while (!isAtEnd() && std::isspace(currentChar())) {
        advance();
    }
}

void Lexer::skipComment() {
    // Single line comment: //
    if (peek() == '/' && peek(1) == '/') {
        while (!isAtEnd() && currentChar() != '\n') {
            advance();
        }
    }
    // Multi-line comment: /* */
    else if (peek() == '/' && peek(1) == '*') {
        advance(); // '/'
        advance(); // '*'
        while (!isAtEnd() && !(peek() == '*' && peek(1) == '/')) {
            advance();
        }
        if (!isAtEnd()) {
            advance(); // '*'
            advance(); // '/'
        }
    }
}

Token Lexer::makeToken(TokenType type, const std::string& lexeme) {
    return Token(type, lexeme, line, column - lexeme.length());
}

Token Lexer::makeErrorToken(const std::string& message) {
    return Token(TokenType::UNKNOWN, message, line, column);
}

bool Lexer::isAlpha(char c) const {
    return std::isalpha(c) || c == '_';
}

bool Lexer::isAlphaNumeric(char c) const {
    return isAlpha(c) || std::isdigit(c);
}

bool Lexer::isDigit(char c) const {
    return std::isdigit(c);
}

Token Lexer::identifier() {
    size_t start = position - 1;
    
    while (isAlphaNumeric(peek())) {
        advance();
    }
    
    std::string lexeme = source.substr(start, position - start);
    
    // Check for keywords
    static const std::unordered_map<std::string, TokenType> keywords = {
        // Keywords
        {"func", TokenType::KW_FUNC},
        {"struct", TokenType::KW_STRUCT},
        {"return", TokenType::KW_RETURN},
        {"if", TokenType::KW_IF},
        {"else", TokenType::KW_ELSE},
        {"for", TokenType::KW_FOR},
        {"while", TokenType::KW_WHILE},
        {"use", TokenType::KW_USE},
        {"hyper_pointer", TokenType::KW_HYPER_POINTER},
        {"const", TokenType::KW_CONST},
        {"true", TokenType::KW_TRUE},
        {"false", TokenType::KW_FALSE},
        {"null", TokenType::KW_NULL},
        
        // Types
        {"uint8", TokenType::TYPE_UINT8},
        {"uint16", TokenType::TYPE_UINT16},
        {"uint32", TokenType::TYPE_UINT32},
        {"uint64", TokenType::TYPE_UINT64},
        {"int8", TokenType::TYPE_INT8},
        {"int16", TokenType::TYPE_INT16},
        {"int32", TokenType::TYPE_INT32},
        {"int64", TokenType::TYPE_INT64},
        {"float32", TokenType::TYPE_FLOAT32},
        {"float64", TokenType::TYPE_FLOAT64},
        {"float", TokenType::TYPE_FLOAT},
        {"double", TokenType::TYPE_DOUBLE},
        {"bool", TokenType::TYPE_BOOL},
        {"string", TokenType::TYPE_STRING},
        {"void", TokenType::TYPE_VOID}
    };
    
    auto it = keywords.find(lexeme);
    if (it != keywords.end()) {
        return makeToken(it->second, lexeme);
    }
    
    return makeToken(TokenType::IDENTIFIER, lexeme);
}

Token Lexer::number() {
    size_t start = position - 1;
    bool isFloat = false;
    
    while (isDigit(peek())) {
        advance();
    }
    
    // Check for decimal point
    if (peek() == '.' && isDigit(peek(1))) {
        isFloat = true;
        advance(); // '.'
        while (isDigit(peek())) {
            advance();
        }
    }
    
    std::string lexeme = source.substr(start, position - start);
    
    if (isFloat) {
        return makeToken(TokenType::LITERAL_FLOAT, lexeme);
    }
    return makeToken(TokenType::LITERAL_INT, lexeme);
}

Token Lexer::string() {
    size_t start = position - 1;
    char quote = currentChar(); // ' or "
    
    while (!isAtEnd() && currentChar() != quote) {
        if (currentChar() == '\\') {
            advance(); // Skip escape character
        }
        advance();
    }
    
    if (isAtEnd()) {
        return makeErrorToken("Unterminated string");
    }
    
    advance(); // Closing quote
    std::string lexeme = source.substr(start, position - start);
    return makeToken(TokenType::LITERAL_STRING, lexeme);
}

Token Lexer::character() {
    size_t start = position - 1;
    
    if (peek() == '\\') {
        advance(); // Escape character
        advance(); // Escaped character
    } else {
        advance(); // Character
    }
    
    if (isAtEnd() || currentChar() != '\'') {
        return makeErrorToken("Unterminated character literal");
    }
    
    advance(); // Closing quote
    std::string lexeme = source.substr(start, position - start);
    return makeToken(TokenType::LITERAL_CHAR, lexeme);
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    
    while (!isAtEnd()) {
        skipWhitespace();
        
        if (isAtEnd()) break;
        
        char c = advance();
        
        // Skip comments
        if (c == '/' && (peek() == '/' || peek() == '*')) {
            skipComment();
            continue;
        }
        
        switch (c) {
            // Operators
            case '+': tokens.push_back(makeToken(TokenType::OP_PLUS, "+")); break;
            case '-': 
                if (peek() == '>') {
                    advance();
                    tokens.push_back(makeToken(TokenType::OP_ARROW, "->"));
                } else {
                    tokens.push_back(makeToken(TokenType::OP_MINUS, "-"));
                }
                break;
            case '*': tokens.push_back(makeToken(TokenType::OP_MULTIPLY, "*")); break;
            case '/': tokens.push_back(makeToken(TokenType::OP_DIVIDE, "/")); break;
            case '%': tokens.push_back(makeToken(TokenType::OP_MODULO, "%")); break;
            
            // Assignment and comparison
            case '=':
                if (peek() == '=') {
                    advance();
                    tokens.push_back(makeToken(TokenType::OP_EQUAL, "=="));
                } else {
                    tokens.push_back(makeToken(TokenType::OP_ASSIGN, "="));
                }
                break;
            case '!':
                if (peek() == '=') {
                    advance();
                    tokens.push_back(makeToken(TokenType::OP_NOT_EQUAL, "!="));
                } else {
                    tokens.push_back(makeToken(TokenType::OP_NOT, "!"));
                }
                break;
            case '<':
                if (peek() == '=') {
                    advance();
                    tokens.push_back(makeToken(TokenType::OP_LESS_EQUAL, "<="));
                } else {
                    tokens.push_back(makeToken(TokenType::OP_LESS, "<"));
                }
                break;
            case '>':
                if (peek() == '=') {
                    advance();
                    tokens.push_back(makeToken(TokenType::OP_GREATER_EQUAL, ">="));
                } else {
                    tokens.push_back(makeToken(TokenType::OP_GREATER, ">"));
                }
                break;
            
            // Logical operators
            case '&':
                if (peek() == '&') {
                    advance();
                    tokens.push_back(makeToken(TokenType::OP_AND, "&&"));
                }
                break;
            case '|':
                if (peek() == '|') {
                    advance();
                    tokens.push_back(makeToken(TokenType::OP_OR, "||"));
                }
                break;
            
            // Delimiters
            case '(': tokens.push_back(makeToken(TokenType::LPAREN, "(")); break;
            case ')': tokens.push_back(makeToken(TokenType::RPAREN, ")")); break;
            case '{': tokens.push_back(makeToken(TokenType::LBRACE, "{")); break;
            case '}': tokens.push_back(makeToken(TokenType::RBRACE, "}")); break;
            case '[': tokens.push_back(makeToken(TokenType::LBRACKET, "[")); break;
            case ']': tokens.push_back(makeToken(TokenType::RBRACKET, "]")); break;
            case ';': tokens.push_back(makeToken(TokenType::SEMICOLON, ";")); break;
            case ',': tokens.push_back(makeToken(TokenType::COMMA, ",")); break;
            case ':': tokens.push_back(makeToken(TokenType::COLON, ":")); break;
            case '.': tokens.push_back(makeToken(TokenType::DOT, ".")); break;
            
            // String and character literals
            case '"': tokens.push_back(string()); break;
            case '\'': tokens.push_back(character()); break;
            
            // Numbers and identifiers
            default:
                if (isDigit(c)) {
                    tokens.push_back(number());
                } else if (isAlpha(c)) {
                    tokens.push_back(identifier());
                } else {
                    tokens.push_back(makeErrorToken(std::string("Unknown character: ") + c));
                }
                break;
        }
    }
    
    tokens.push_back(makeToken(TokenType::EOF, "", line, column));
    return tokens;
}

} // namespace inoto