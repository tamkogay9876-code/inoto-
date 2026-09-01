#ifndef INOTO_LEXER_H
#define INOTO_LEXER_H

#include "token.h"
#include <string>
#include <vector>
#include <cctype>

namespace inoto {

class Lexer {
private:
    std::string source;
    size_t position;
    size_t line;
    size_t column;
    
    char currentChar() const;
    char advance();
    char peek(int offset = 0) const;
    bool isAtEnd() const;
    void skipWhitespace();
    void skipComment();
    Token makeToken(TokenType type, const std::string& lexeme);
    Token makeErrorToken(const std::string& message);
    
    Token identifier();
    Token number();
    Token string();
    Token character();
    
public:
    Lexer(const std::string& source);
    std::vector<Token> tokenize();
    
private:
    // Helper methods for identifier parsing
    bool isAlpha(char c) const;
    bool isAlphaNumeric(char c) const;
    bool isDigit(char c) const;
};

} // namespace inoto

#endif // INOTO_LEXER_H