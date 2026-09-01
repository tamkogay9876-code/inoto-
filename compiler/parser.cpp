#include "parser.h"
#include <iostream>

namespace inoto {

Parser::Parser(const std::vector<Token>& tok) 
    : tokens(tok), current(0) {}

Token Parser::peek() const {
    if (isAtEnd()) return tokens.back();
    return tokens[current];
}

Token Parser::previous() const {
    if (current == 0) return tokens[0];
    return tokens[current - 1];
}

Token Parser::advance() {
    if (!isAtEnd()) current++;
    return previous();
}

bool Parser::isAtEnd() const {
    return peek().type == TokenType::EOF;
}

bool Parser::check(TokenType type) const {
    if (isAtEnd()) return false;
    return peek().type == type;
}

bool Parser::match(TokenType type) {
    if (check(type)) {
        advance();
        return true;
    }
    return false;
}

Token Parser::consume(TokenType type, const std::string& message) {
    if (check(type)) return advance();
    throw error(peek(), message);
}

ParseError Parser::error(Token token, const std::string& message) {
    return ParseError(message + " at line " + std::to_string(token.line), 
                      token.line, token.column);
}

void Parser::synchronize() {
    advance();
    
    while (!isAtEnd()) {
        if (previous().type == TokenType::SEMICOLON) return;
        
        switch (peek().type) {
            case TokenType::KW_FUNC:
            case TokenType::KW_STRUCT:
            case TokenType::KW_USE:
            case TokenType::KW_IF:
            case TokenType::KW_WHILE:
            case TokenType::KW_RETURN:
                return;
            default:
                break;
        }
        
        advance();
    }
}

std::unique_ptr<Program> Parser::parse() {
    try {
        return parseProgram();
    } catch (const ParseError& e) {
        std::cerr << "Parse error: " << e.what() << std::endl;
        return nullptr;
    }
}

std::unique_ptr<Program> Parser::parseProgram() {
    std::vector<std::unique_ptr<DeclNode>> declarations;
    
    while (!isAtEnd()) {
        try {
            declarations.push_back(parseDeclaration());
        } catch (const ParseError& e) {
            std::cerr << "Error: " << e.what() << std::endl;
            synchronize();
        }
    }
    
    return std::make_unique<Program>(std::move(declarations));
}

std::unique_ptr<DeclNode> Parser::parseDeclaration() {
    if (match(TokenType::KW_USE)) {
        return parseUseDecl();
    }
    if (match(TokenType::KW_FUNC)) {
        return parseFuncDecl();
    }
    if (match(TokenType::KW_STRUCT)) {
        return parseStructDecl();
    }
    
    return parseVarDecl();
}

std::unique_ptr<DeclNode> Parser::parseUseDecl() {
    Token moduleName = consume(TokenType::IDENTIFIER, "Expected module name after 'use'");
    consume(TokenType::SEMICOLON, "Expected ';' after use declaration");
    return std::make_unique<UseDecl>(moduleName);
}

std::unique_ptr<DeclNode> Parser::parseFuncDecl() {
    Token name = consume(TokenType::IDENTIFIER, "Expected function name");
    
    consume(TokenType::LPAREN, "Expected '(' after function name");
    
    std::vector<std::unique_ptr<VarDecl>> parameters;
    if (!check(TokenType::RPAREN)) {
        do {
            Token paramName = consume(TokenType::IDENTIFIER, "Expected parameter name");
            Token paramType = consume(TokenType::IDENTIFIER, "Expected parameter type");
            parameters.push_back(std::make_unique<VarDecl>(paramName, paramType));
        } while (match(TokenType::COMMA));
    }
    
    consume(TokenType::RPAREN, "Expected ')' after parameters");
    
    Token returnType = TokenType::IDENTIFIER;
    if (match(TokenType::ARROW)) {
        returnType = consume(TokenType::IDENTIFIER, "Expected return type after '->'");
    }
    
    std::unique_ptr<BlockStmt> body = parseBlock();
    
    return std::make_unique<FuncDecl>(name, returnType, std::move(parameters), std::move(body));
}

std::unique_ptr<DeclNode> Parser::parseStructDecl() {
    Token name = consume(TokenType::IDENTIFIER, "Expected struct name");
    
    consume(TokenType::LBRACE, "Expected '{' after struct name");
    
    std::vector<std::unique_ptr<VarDecl>> fields;
    while (!check(TokenType::RBRACE) && !isAtEnd()) {
        Token fieldName = consume(TokenType::IDENTIFIER, "Expected field name");
        Token fieldType = consume(TokenType::IDENTIFIER, "Expected field type");
        consume(TokenType::SEMICOLON, "Expected ';' after field declaration");
        fields.push_back(std::make_unique<VarDecl>(fieldName, fieldType));
    }
    
    consume(TokenType::RBRACE, "Expected '}' after struct fields");
    
    return std::make_unique<StructDecl>(name, std::move(fields));
}

std::unique_ptr<DeclNode> Parser::parseVarDecl() {
    Token name = consume(TokenType::IDENTIFIER, "Expected variable name");
    Token type = TokenType::IDENTIFIER;
    
    // Type is optional (can be inferred)
    if (check(TokenType::IDENTIFIER) && !check(TokenType::KW_FUNC) && 
        !check(TokenType::KW_STRUCT) && !check(TokenType::KW_USE)) {
        type = advance();
    }
    
    std::unique_ptr<ExprNode> initializer = nullptr;
    if (match(TokenType::OP_ASSIGN)) {
        initializer = parseExpression();
    }
    
    consume(TokenType::SEMICOLON, "Expected ';' after variable declaration");
    
    return std::make_unique<VarDecl>(name, type, std::move(initializer));
}

std::unique_ptr<StmtNode> Parser::parseStatement() {
    if (match(TokenType::KW_RETURN)) {
        return parseReturnStmt();
    }
    if (match(TokenType::KW_IF)) {
        return parseIfStmt();
    }
    if (match(TokenType::KW_WHILE)) {
        return parseWhileStmt();
    }
    if (match(TokenType::LBRACE)) {
        return parseBlock();
    }
    
    return parseExprStmt();
}

std::unique_ptr<StmtNode> Parser::parseReturnStmt() {
    std::unique_ptr<ExprNode> value = nullptr;
    if (!check(TokenType::SEMICOLON)) {
        value = parseExpression();
    }
    
    consume(TokenType::SEMICOLON, "Expected ';' after return value");
    return std::make_unique<ReturnStmt>(std::move(value));
}

std::unique_ptr<StmtNode> Parser::parseIfStmt() {
    consume(TokenType::LPAREN, "Expected '(' after 'if'");
    std::unique_ptr<ExprNode> condition = parseExpression();
    consume(TokenType::RPAREN, "Expected ')' after if condition");
    
    std::unique_ptr<StmtNode> thenBranch = parseStatement();
    std::unique_ptr<StmtNode> elseBranch = nullptr;
    
    if (match(TokenType::KW_ELSE)) {
        elseBranch = parseStatement();
    }
    
    return std::make_unique<IfStmt>(std::move(condition), std::move(thenBranch), std::move(elseBranch));
}

std::unique_ptr<StmtNode> Parser::parseWhileStmt() {
    consume(TokenType::LPAREN, "Expected '(' after 'while'");
    std::unique_ptr<ExprNode> condition = parseExpression();
    consume(TokenType::RPAREN, "Expected ')' after while condition");
    
    std::unique_ptr<StmtNode> body = parseStatement();
    
    return std::make_unique<WhileStmt>(std::move(condition), std::move(body));
}

std::unique_ptr<StmtNode> Parser::parseBlock() {
    std::vector<std::unique_ptr<StmtNode>> statements;
    
    while (!check(TokenType::RBRACE) && !isAtEnd()) {
        statements.push_back(parseDeclaration());
    }
    
    consume(TokenType::RBRACE, "Expected '}' after block");
    return std::make_unique<BlockStmt>(std::move(statements));
}

std::unique_ptr<StmtNode> Parser::parseExprStmt() {
    std::unique_ptr<ExprNode> expr = parseExpression();
    consume(TokenType::SEMICOLON, "Expected ';' after expression");
    return std::make_unique<ExprStmt>(std::move(expr));
}

std::unique_ptr<ExprNode> Parser::parseExpression() {
    return parseAssignment();
}

std::unique_ptr<ExprNode> Parser::parseAssignment() {
    std::unique_ptr<ExprNode> expr = parseLogicalOr();
    
    if (match(TokenType::OP_ASSIGN)) {
        Token op = previous();
        std::unique_ptr<ExprNode> value = parseAssignment();
        
        if (auto* ident = dynamic_cast<IdentifierExpr*>(expr.get())) {
            return std::make_unique<BinaryExpr>(std::move(expr), op, std::move(value));
        }
        
        throw error(op, "Invalid assignment target");
    }
    
    return expr;
}

std::unique_ptr<ExprNode> Parser::parseLogicalOr() {
    std::unique_ptr<ExprNode> expr = parseLogicalAnd();
    
    while (match(TokenType::OP_OR)) {
        Token op = previous();
        std::unique_ptr<ExprNode> right = parseLogicalAnd();
        expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
    }
    
    return expr;
}

std::unique_ptr<ExprNode> Parser::parseLogicalAnd() {
    std::unique_ptr<ExprNode> expr = parseEquality();
    
    while (match(TokenType::OP_AND)) {
        Token op = previous();
        std::unique_ptr<ExprNode> right = parseEquality();
        expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
    }
    
    return expr;
}

std::unique_ptr<ExprNode> Parser::parseEquality() {
    std::unique_ptr<ExprNode> expr = parseComparison();
    
    while (match(TokenType::OP_EQUAL) || match(TokenType::OP_NOT_EQUAL)) {
        Token op = previous();
        std::unique_ptr<ExprNode> right = parseComparison();
        expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
    }
    
    return expr;
}

std::unique_ptr<ExprNode> Parser::parseComparison() {
    std::unique_ptr<ExprNode> expr = parseTerm();
    
    while (match(TokenType::OP_LESS) || match(TokenType::OP_LESS_EQUAL) ||
           match(TokenType::OP_GREATER) || match(TokenType::OP_GREATER_EQUAL)) {
        Token op = previous();
        std::unique_ptr<ExprNode> right = parseTerm();
        expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
    }
    
    return expr;
}

std::unique_ptr<ExprNode> Parser::parseTerm() {
    std::unique_ptr<ExprNode> expr = parseFactor();
    
    while (match(TokenType::OP_PLUS) || match(TokenType::OP_MINUS)) {
        Token op = previous();
        std::unique_ptr<ExprNode> right = parseFactor();
        expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
    }
    
    return expr;
}

std::unique_ptr<ExprNode> Parser::parseFactor() {
    std::unique_ptr<ExprNode> expr = parseUnary();
    
    while (match(TokenType::OP_MULTIPLY) || match(TokenType::OP_DIVIDE) || 
           match(TokenType::OP_MODULO)) {
        Token op = previous();
        std::unique_ptr<ExprNode> right = parseUnary();
        expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
    }
    
    return expr;
}

std::unique_ptr<ExprNode> Parser::parseUnary() {
    if (match(TokenType::OP_MINUS) || match(TokenType::OP_NOT)) {
        Token op = previous();
        std::unique_ptr<ExprNode> operand = parseUnary();
        return std::make_unique<UnaryExpr>(op, std::move(operand));
    }
    
    return parseCall();
}

std::unique_ptr<ExprNode> Parser::parseCall() {
    std::unique_ptr<ExprNode> expr = parsePrimary();
    
    while (true) {
        if (match(TokenType::LPAREN)) {
            std::vector<std::unique_ptr<ExprNode>> arguments;
            
            if (!check(TokenType::RPAREN)) {
                do {
                    arguments.push_back(parseExpression());
                } while (match(TokenType::COMMA));
            }
            
            consume(TokenType::RPAREN, "Expected ')' after arguments");
            expr = std::make_unique<CallExpr>(std::move(expr), std::move(arguments));
        } else {
            break;
        }
    }
    
    return expr;
}

std::unique_ptr<ExprNode> Parser::parsePrimary() {
    if (match(TokenType::LITERAL_INT)) {
        return std::make_unique<LiteralExpr>(previous());
    }
    if (match(TokenType::LITERAL_FLOAT)) {
        return std::make_unique<LiteralExpr>(previous());
    }
    if (match(TokenType::LITERAL_STRING)) {
        return std::make_unique<LiteralExpr>(previous());
    }
    if (match(TokenType::LITERAL_CHAR)) {
        return std::make_unique<LiteralExpr>(previous());
    }
    if (match(TokenType::KW_TRUE)) {
        return std::make_unique<LiteralExpr>(previous());
    }
    if (match(TokenType::KW_FALSE)) {
        return std::make_unique<LiteralExpr>(previous());
    }
    if (match(TokenType::KW_NULL)) {
        return std::make_unique<LiteralExpr>(previous());
    }
    if (match(TokenType::IDENTIFIER)) {
        return std::make_unique<IdentifierExpr>(previous());
    }
    if (match(TokenType::LPAREN)) {
        std::unique_ptr<ExprNode> expr = parseExpression();
        consume(TokenType::RPAREN, "Expected ')' after expression");
        return expr;
    }
    
    throw error(peek(), "Expected expression");
}

} // namespace inoto