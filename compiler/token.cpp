#include "token.h"
#include <sstream>

namespace inoto {

std::string Token::toString() const {
    std::ostringstream oss;
    oss << "Token{" << tokenTypeToString(type) << ", '" << lexeme 
        << "', line=" << line << ", col=" << column << "}";
    return oss.str();
}

std::string tokenTypeToString(TokenType type) {
    switch (type) {
        // Keywords
        case TokenType::KW_FUNC: return "FUNC";
        case TokenType::KW_STRUCT: return "STRUCT";
        case TokenType::KW_RETURN: return "RETURN";
        case TokenType::KW_IF: return "IF";
        case TokenType::KW_ELSE: return "ELSE";
        case TokenType::KW_FOR: return "FOR";
        case TokenType::KW_WHILE: return "WHILE";
        case TokenType::KW_USE: return "USE";
        case TokenType::KW_HYPER_POINTER: return "HYPER_POINTER";
        case TokenType::KW_CONST: return "CONST";
        case TokenType::KW_TRUE: return "TRUE";
        case TokenType::KW_FALSE: return "FALSE";
        case TokenType::KW_NULL: return "NULL";
        
        // Types
        case TokenType::TYPE_UINT8: return "UINT8";
        case TokenType::TYPE_UINT16: return "UINT16";
        case TokenType::TYPE_UINT32: return "UINT32";
        case TokenType::TYPE_UINT64: return "UINT64";
        case TokenType::TYPE_INT8: return "INT8";
        case TokenType::TYPE_INT16: return "INT16";
        case TokenType::TYPE_INT32: return "INT32";
        case TokenType::TYPE_INT64: return "INT64";
        case TokenType::TYPE_FLOAT32: return "FLOAT32";
        case TokenType::TYPE_FLOAT64: return "FLOAT64";
        case TokenType::TYPE_FLOAT: return "FLOAT";
        case TokenType::TYPE_DOUBLE: return "DOUBLE";
        case TokenType::TYPE_BOOL: return "BOOL";
        case TokenType::TYPE_STRING: return "STRING";
        case TokenType::TYPE_VOID: return "VOID";
        
        // Operators
        case TokenType::OP_PLUS: return "PLUS";
        case TokenType::OP_MINUS: return "MINUS";
        case TokenType::OP_MULTIPLY: return "MULTIPLY";
        case TokenType::OP_DIVIDE: return "DIVIDE";
        case TokenType::OP_MODULO: return "MODULO";
        case TokenType::OP_ASSIGN: return "ASSIGN";
        case TokenType::OP_EQUAL: return "EQUAL";
        case TokenType::OP_NOT_EQUAL: return "NOT_EQUAL";
        case TokenType::OP_LESS: return "LESS";
        case TokenType::OP_LESS_EQUAL: return "LESS_EQUAL";
        case TokenType::OP_GREATER: return "GREATER";
        case TokenType::OP_GREATER_EQUAL: return "GREATER_EQUAL";
        case TokenType::OP_AND: return "AND";
        case TokenType::OP_OR: return "OR";
        case TokenType::OP_NOT: return "NOT";
        case TokenType::OP_ARROW: return "ARROW";
        
        // Delimiters
        case TokenType::LPAREN: return "LPAREN";
        case TokenType::RPAREN: return "RPAREN";
        case TokenType::LBRACE: return "LBRACE";
        case TokenType::RBRACE: return "RBRACE";
        case TokenType::LBRACKET: return "LBRACKET";
        case TokenType::RBRACKET: return "RBRACKET";
        case TokenType::SEMICOLON: return "SEMICOLON";
        case TokenType::COMMA: return "COMMA";
        case TokenType::COLON: return "COLON";
        case TokenType::DOT: return "DOT";
        
        // Literals
        case TokenType::LITERAL_INT: return "INT_LITERAL";
        case TokenType::LITERAL_FLOAT: return "FLOAT_LITERAL";
        case TokenType::LITERAL_STRING: return "STRING_LITERAL";
        case TokenType::LITERAL_CHAR: return "CHAR_LITERAL";
        
        // Identifiers
        case TokenType::IDENTIFIER: return "IDENTIFIER";
        
        // Special
        case TokenType::EOF: return "EOF";
        case TokenType::UNKNOWN: return "UNKNOWN";
        
        default: return "UNKNOWN";
    }
}

} // namespace inoto