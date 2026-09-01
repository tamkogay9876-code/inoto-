#ifndef INOTO_PARSER_H
#define INOTO_PARSER_H

#include "token.h"
#include "ast.h"
#include <vector>
#include <memory>
#include <stdexcept>

namespace inoto {

class ParseError : public std::runtime_error {
public:
    ParseError(const std::string& message, int line, int column)
        : std::runtime_error(message), line(line), column(column) {}
    
    int line;
    int column;
};

class Parser {
private:
    std::vector<Token> tokens;
    size_t current;
    
    // Token handling
    Token peek() const;
    Token previous() const;
    Token advance();
    bool isAtEnd() const;
    bool check(TokenType type) const;
    bool match(TokenType type);
    Token consume(TokenType type, const std::string& message);
    
    // Error handling
    ParseError error(Token token, const std::string& message);
    void synchronize();
    
    // Parsing methods (precedence climbing)
    std::unique_ptr<Program> parseProgram();
    std::unique_ptr<DeclNode> parseDeclaration();
    std::unique_ptr<DeclNode> parseFuncDecl();
    std::unique_ptr<DeclNode> parseStructDecl();
    std::unique_ptr<DeclNode> parseVarDecl();
    std::unique_ptr<DeclNode> parseUseDecl();
    
    std::unique_ptr<StmtNode> parseStatement();
    std::unique_ptr<StmtNode> parseExprStmt();
    std::unique_ptr<StmtNode> parseReturnStmt();
    std::unique_ptr<StmtNode> parseIfStmt();
    std::unique_ptr<StmtNode> parseWhileStmt();
    std::unique_ptr<StmtNode> parseBlock();
    
    std::unique_ptr<ExprNode> parseExpression();
    std::unique_ptr<ExprNode> parseAssignment();
    std::unique_ptr<ExprNode> parseLogicalOr();
    std::unique_ptr<ExprNode> parseLogicalAnd();
    std::unique_ptr<ExprNode> parseEquality();
    std::unique_ptr<ExprNode> parseComparison();
    std::unique_ptr<ExprNode> parseTerm();
    std::unique_ptr<ExprNode> parseFactor();
    std::unique_ptr<ExprNode> parseUnary();
    std::unique_ptr<ExprNode> parseCall();
    std::unique_ptr<ExprNode> parsePrimary();
    
public:
    Parser(const std::vector<Token>& tokens);
    std::unique_ptr<Program> parse();
};

} // namespace inoto

#endif // INOTO_PARSER_H