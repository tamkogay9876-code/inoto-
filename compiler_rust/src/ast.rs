use crate::token::Token;
use std::fmt;

// Base AST node
#[derive(Debug)]
pub enum ASTNode {
    Expr(ExprNode),
    Stmt(StmtNode),
    Decl(DeclNode),
}

// Expression nodes
#[derive(Debug)]
pub enum ExprNode {
    Literal(LiteralExpr),
    Identifier(IdentifierExpr),
    Binary(BinaryExpr),
    Unary(UnaryExpr),
    Call(CallExpr),
}

#[derive(Debug)]
pub struct LiteralExpr {
    pub value: Token,
}

#[derive(Debug)]
pub struct IdentifierExpr {
    pub name: Token,
}

#[derive(Debug)]
pub struct BinaryExpr {
    pub left: Box<ExprNode>,
    pub op: Token,
    pub right: Box<ExprNode>,
}

#[derive(Debug)]
pub struct UnaryExpr {
    pub op: Token,
    pub operand: Box<ExprNode>,
}

#[derive(Debug)]
pub struct CallExpr {
    pub callee: Box<ExprNode>,
    pub arguments: Vec<Box<ExprNode>>,
}

// Statement nodes
#[derive(Debug)]
pub enum StmtNode {
    Expr(ExprStmt),
    Return(ReturnStmt),
    If(IfStmt),
    While(WhileStmt),
    Block(BlockStmt),
}

#[derive(Debug)]
pub struct ExprStmt {
    pub expression: Box<ExprNode>,
}

#[derive(Debug)]
pub struct ReturnStmt {
    pub value: Option<Box<ExprNode>>,
}

#[derive(Debug)]
pub struct IfStmt {
    pub condition: ExprNode,
    pub then_branch: Box<StmtNode>,
    pub else_branch: Option<Box<StmtNode>>,
}

#[derive(Debug)]
pub struct WhileStmt {
    pub condition: ExprNode,
    pub body: Box<StmtNode>,
}

#[derive(Debug)]
pub struct BlockStmt {
    pub statements: Vec<ASTNode>,
}

// Declaration nodes
#[derive(Debug)]
pub enum DeclNode {
    Var(VarDecl),
    Func(FuncDecl),
    Struct(StructDecl),
    Use(UseDecl),
}

#[derive(Debug)]
pub struct VarDecl {
    pub name: Token,
    pub var_type: Token,
    pub initializer: Option<ExprNode>,
}

#[derive(Debug)]
pub struct FuncDecl {
    pub name: Token,
    pub return_type: Token,
    pub parameters: Vec<VarDecl>,
    pub body: BlockStmt,
}

#[derive(Debug)]
pub struct StructDecl {
    pub name: Token,
    pub fields: Vec<VarDecl>,
}

#[derive(Debug)]
pub struct UseDecl {
    pub module_name: Token,
}

// Program node (root)
#[derive(Debug)]
pub struct Program {
    pub declarations: Vec<DeclNode>,
}

impl fmt::Display for Program {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        writeln!(f, "Program {{")?;
        for decl in &self.declarations {
            writeln!(f, "  {:?}", decl)?;
        }
        writeln!(f, "}}")
    }
}