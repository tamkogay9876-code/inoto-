#ifndef INOTO_TOKEN_H
#define INOTO_TOKEN_H

#include <string>
#include <vector>

namespace inoto {

// Token types for Inoto language
enum class TokenType {
    // Keywords
    KW_FUNC,
    KW_STRUCT,
    KW_RETURN,
    KW_IF,
    KW_ELSE,
    KW_FOR,
    KW_WHILE,
    KW_USE,
    KW_HYPER_POINTER,
    KW_CONST,
    KW_TRUE,
    KW_FALSE,
    KW_NULL,
    
    // Types
    TYPE_UINT8,
    TYPE_UINT16,
    TYPE_UINT32,
    TYPE_UINT64,
    TYPE_INT8,
    TYPE_INT16,
    TYPE_INT32,
    TYPE_INT64,
    TYPE_FLOAT32,
    TYPE_FLOAT64,
    TYPE_FLOAT,
    TYPE_DOUBLE,
    TYPE_BOOL,
    TYPE_STRING,
    TYPE_VOID,
    
    // Operators
    OP_PLUS,
    OP_MINUS,
    OP_MULTIPLY,
    OP_DIVIDE,
    OP_MODULO,
    OP_ASSIGN,
    OP_EQUAL,
    OP_NOT_EQUAL,
    OP_LESS,
    OP_LESS_EQUAL,
    OP_GREATER,
    OP_GREATER_EQUAL,
    OP_AND,
    OP_OR,
    OP_NOT,
    OP_ARROW,
    
    // Delimiters
    LPAREN,
    RPAREN,
    LBRACE,
    RBRACE,
    LBRACKET,
    RBRACKET,
    SEMICOLON,
    COMMA,
    COLON,
    DOT,
    
    // Literals
    LITERAL_INT,
    LITERAL_FLOAT,
    LITERAL_STRING,
    LITERAL_CHAR,
    
    // Identifiers
    IDENTIFIER,
    
    // Special
    EOF,
    UNKNOWN
};

// Token structure
struct Token {
    TokenType type;
    std::string lexeme;
    int line;
    int column;
    
    Token(TokenType t, const std::string& lex, int l, int c)
        : type(t), lexeme(lex), line(l), column(c) {}
    
    std::string toString() const;
};

// Token types names
std::string tokenTypeToString(TokenType type);

} // namespace inoto

#endif // INOTO_TOKEN_H