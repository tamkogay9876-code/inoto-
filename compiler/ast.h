#ifndef INOTO_AST_H
#define INOTO_AST_H

#include "token.h"
#include <memory>
#include <vector>
#include <string>

namespace inoto {

// Base AST node class
class ASTNode {
public:
    virtual ~ASTNode() = default;
    virtual std::string toString() const = 0;
};

// Expression nodes
class ExprNode : public ASTNode {};

class LiteralExpr : public ExprNode {
public:
    Token value;
    
    LiteralExpr(const Token& val) : value(val) {}
    std::string toString() const override;
};

class IdentifierExpr : public ExprNode {
public:
    Token name;
    
    IdentifierExpr(const Token& n) : name(n) {}
    std::string toString() const override;
};

class BinaryExpr : public ExprNode {
public:
    std::unique_ptr<ExprNode> left;
    Token op;
    std::unique_ptr<ExprNode> right;
    
    BinaryExpr(std::unique_ptr<ExprNode> l, Token o, std::unique_ptr<ExprNode> r)
        : left(std::move(l)), op(o), right(std::move(r)) {}
    std::string toString() const override;
};

class UnaryExpr : public ExprNode {
public:
    Token op;
    std::unique_ptr<ExprNode> operand;
    
    UnaryExpr(Token o, std::unique_ptr<ExprNode> opnd)
        : op(o), operand(std::move(opnd)) {}
    std::string toString() const override;
};

class CallExpr : public ExprNode {
public:
    std::unique_ptr<ExprNode> callee;
    std::vector<std::unique_ptr<ExprNode>> arguments;
    
    CallExpr(std::unique_ptr<ExprNode> c, std::vector<std::unique_ptr<ExprNode>> args)
        : callee(std::move(c)), arguments(std::move(args)) {}
    std::string toString() const override;
};

// Statement nodes
class StmtNode : public ASTNode {};

class ExprStmt : public StmtNode {
public:
    std::unique_ptr<ExprNode> expression;
    
    ExprStmt(std::unique_ptr<ExprNode> expr) : expression(std::move(expr)) {}
    std::string toString() const override;
};

class ReturnStmt : public StmtNode {
public:
    std::unique_ptr<ExprNode> value;
    
    ReturnStmt(std::unique_ptr<ExprNode> val) : value(std::move(val)) {}
    std::string toString() const override;
};

class IfStmt : public StmtNode {
public:
    std::unique_ptr<ExprNode> condition;
    std::unique_ptr<StmtNode> thenBranch;
    std::unique_ptr<StmtNode> elseBranch;
    
    IfStmt(std::unique_ptr<ExprNode> cond, std::unique_ptr<StmtNode> then, 
           std::unique_ptr<StmtNode> els = nullptr)
        : condition(std::move(cond)), thenBranch(std::move(then)), elseBranch(std::move(els)) {}
    std::string toString() const override;
};

class WhileStmt : public StmtNode {
public:
    std::unique_ptr<ExprNode> condition;
    std::unique_ptr<StmtNode> body;
    
    WhileStmt(std::unique_ptr<ExprNode> cond, std::unique_ptr<StmtNode> b)
        : condition(std::move(cond)), body(std::move(b)) {}
    std::string toString() const override;
};

class BlockStmt : public StmtNode {
public:
    std::vector<std::unique_ptr<StmtNode>> statements;
    
    BlockStmt(std::vector<std::unique_ptr<StmtNode>> stmts) : statements(std::move(stmts)) {}
    std::string toString() const override;
};

// Declaration nodes
class DeclNode : public ASTNode {};

class VarDecl : public DeclNode {
public:
    Token name;
    Token type;
    std::unique_ptr<ExprNode> initializer;
    
    VarDecl(Token n, Token t, std::unique_ptr<ExprNode> init = nullptr)
        : name(n), type(t), initializer(std::move(init)) {}
    std::string toString() const override;
};

class FuncDecl : public DeclNode {
public:
    Token name;
    Token returnType;
    std::vector<std::unique_ptr<VarDecl>> parameters;
    std::unique_ptr<BlockStmt> body;
    
    FuncDecl(Token n, Token ret, std::vector<std::unique_ptr<VarDecl>> params, 
             std::unique_ptr<BlockStmt> b)
        : name(n), returnType(ret), parameters(std::move(params)), body(std::move(b)) {}
    std::string toString() const override;
};

class StructDecl : public DeclNode {
public:
    Token name;
    std::vector<std::unique_ptr<VarDecl>> fields;
    
    StructDecl(Token n, std::vector<std::unique_ptr<VarDecl>> f)
        : name(n), fields(std::move(f)) {}
    std::string toString() const override;
};

class UseDecl : public DeclNode {
public:
    Token moduleName;
    
    UseDecl(Token n) : moduleName(n) {}
    std::string toString() const override;
};

// Program node (root)
class Program : public ASTNode {
public:
    std::vector<std::unique_ptr<DeclNode>> declarations;
    
    Program(std::vector<std::unique_ptr<DeclNode>> decls) : declarations(std::move(decls)) {}
    std::string toString() const override;
};

} // namespace inoto

#endif // INOTO_AST_H