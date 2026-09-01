use crate::ast::*;
use crate::token::{Token, TokenType};
use thiserror::Error;

use crate::ast::ExprStmt;

#[derive(Error, Debug)]
pub enum ParseError {
    #[error("Unexpected token: {0}")]
    UnexpectedToken(String),
    #[error("Expected {0}, found {1}")]
    ExpectedToken(String, String),
    #[error("Parse error at line {line}, column {column}: {message}")]
    Generic { line: usize, column: usize, message: String },
}

pub struct Parser {
    tokens: Vec<Token>,
    current: usize,
}

impl Parser {
    pub fn new(tokens: Vec<Token>) -> Self {
        Self {
            tokens,
            current: 0,
        }
    }
    
    pub fn parse(&mut self) -> Result<Program, ParseError> {
        let mut declarations = Vec::new();
        let mut iteration_count = 0;
        const MAX_ITERATIONS: usize = 1000;
        
        while !self.is_at_end() {
            iteration_count += 1;
            if iteration_count > MAX_ITERATIONS {
                return Err(ParseError::Generic {
                    line: 0,
                    column: 0,
                    message: "Maximum iterations exceeded - possible infinite loop".to_string(),
                });
            }
            
            match self.parse_declaration() {
                Ok(decl) => declarations.push(decl),
                Err(e) => {
                    self.synchronize();
                    return Err(e);
                }
            }
        }
        
        Ok(Program { declarations })
    }
    
    fn peek(&self) -> &Token {
        if self.is_at_end() {
            &self.tokens[self.tokens.len() - 1]
        } else {
            &self.tokens[self.current]
        }
    }
    
    fn previous(&self) -> &Token {
        &self.tokens[self.current - 1]
    }
    
    fn advance(&mut self) -> &Token {
        if !self.is_at_end() {
            self.current += 1;
        }
        self.previous()
    }
    
    fn is_at_end(&self) -> bool {
        self.peek().token_type == TokenType::EOF
    }
    
    fn check(&self, token_type: TokenType) -> bool {
        !self.is_at_end() && self.peek().token_type == token_type
    }
    
    fn match_token(&mut self, token_type: TokenType) -> bool {
        if self.check(token_type) {
            self.advance();
            return true;
        }
        false
    }
    
    fn consume(&mut self, token_type: TokenType, message: &str) -> Result<&Token, ParseError> {
        if self.check(token_type) {
            Ok(self.advance())
        } else {
            Err(ParseError::ExpectedToken(
                message.to_string(),
                format!("{:?}", self.peek().token_type)
            ))
        }
    }
    
    fn synchronize(&mut self) {
        self.advance();
        
        while !self.is_at_end() {
            if self.previous().token_type == TokenType::Semicolon {
                return;
            }
            
            match self.peek().token_type {
                TokenType::Func | TokenType::Struct | TokenType::Use |
                TokenType::If | TokenType::While | TokenType::Return => return,
                _ => {}
            }
            
            self.advance();
        }
    }
    
    fn parse_declaration(&mut self) -> Result<DeclNode, ParseError> {
        if self.match_token(TokenType::Use) {
            self.parse_use_decl()
        } else if self.match_token(TokenType::Func) {
            self.parse_func_decl()
        } else if self.match_token(TokenType::Struct) {
            self.parse_struct_decl()
        } else {
            self.parse_var_decl()
        }
    }
    
    fn parse_use_decl(&mut self) -> Result<DeclNode, ParseError> {
        let module_name = self.consume(TokenType::Identifier, "Expected module name after 'use'")?.clone();
        self.consume(TokenType::Semicolon, "Expected ';' after use declaration")?;
        Ok(DeclNode::Use(UseDecl { module_name }))
    }
    
    fn parse_func_decl(&mut self) -> Result<DeclNode, ParseError> {
        let name = self.consume(TokenType::Identifier, "Expected function name")?.clone();
        
        self.consume(TokenType::LParen, "Expected '(' after function name")?;
        
        let mut parameters = Vec::new();
        if !self.check(TokenType::RParen) {
            loop {
                let param_name = self.consume(TokenType::Identifier, "Expected parameter name")?.clone();
                let param_type = self.consume(TokenType::Identifier, "Expected parameter type")?.clone();
                parameters.push(VarDecl {
                    name: param_name,
                    var_type: param_type,
                    initializer: None,
                });
                
                if !self.match_token(TokenType::Comma) {
                    break;
                }
            }
        }
        
        self.consume(TokenType::RParen, "Expected ')' after parameters")?;
        
        let return_type = if self.match_token(TokenType::Arrow) {
            self.consume(TokenType::Identifier, "Expected return type after '->'")?.clone()
        } else {
            Token::new(TokenType::Void, "void".to_string(), 0, 0)
        };
        
        let body = self.parse_block()?;
        
        Ok(DeclNode::Func(FuncDecl {
            name,
            return_type,
            parameters,
            body,
        }))
    }
    
    fn parse_struct_decl(&mut self) -> Result<DeclNode, ParseError> {
        let name = self.consume(TokenType::Identifier, "Expected struct name")?.clone();
        
        self.consume(TokenType::LBrace, "Expected '{' after struct name")?;
        
        let mut fields = Vec::new();
        while !self.check(TokenType::RBrace) && !self.is_at_end() {
            let field_name = self.consume(TokenType::Identifier, "Expected field name")?.clone();
            let field_type = self.consume(TokenType::Identifier, "Expected field type")?.clone();
            self.consume(TokenType::Semicolon, "Expected ';' after field declaration")?;
            fields.push(VarDecl {
                name: field_name,
                var_type: field_type,
                initializer: None,
            });
        }
        
        self.consume(TokenType::RBrace, "Expected '}' after struct fields")?;
        
        Ok(DeclNode::Struct(StructDecl { name, fields }))
    }
    
    fn parse_var_decl(&mut self) -> Result<DeclNode, ParseError> {
        let name = self.consume(TokenType::Identifier, "Expected variable name")?.clone();
        
        let var_type = if self.check(TokenType::Identifier) {
            self.advance().clone()
        } else {
            Token::new(TokenType::Identifier, "auto".to_string(), 0, 0)
        };
        
        let initializer = if self.match_token(TokenType::Assign) {
            Some(self.parse_expression()?)
        } else {
            None
        };
        
        self.consume(TokenType::Semicolon, "Expected ';' after variable declaration")?;
        
        Ok(DeclNode::Var(VarDecl {
            name,
            var_type,
            initializer,
        }))
    }
    
    fn parse_statement(&mut self) -> Result<StmtNode, ParseError> {
        if self.match_token(TokenType::Return) {
            self.parse_return_stmt()
        } else if self.match_token(TokenType::If) {
            self.parse_if_stmt()
        } else if self.match_token(TokenType::While) {
            self.parse_while_stmt()
        } else if self.match_token(TokenType::LBrace) {
            Ok(StmtNode::Block(self.parse_block()?))
        } else {
            // Try to parse as expression statement
            let expr = self.parse_expression()?;
            self.consume(TokenType::Semicolon, "Expected ';' after expression")?;
            Ok(StmtNode::Expr(ExprStmt { expression: Box::new(expr) }))
        }
    }
    
    fn parse_return_stmt(&mut self) -> Result<StmtNode, ParseError> {
        let value = if !self.check(TokenType::Semicolon) {
            Some(Box::new(self.parse_expression()?))
        } else {
            None
        };
        
        self.consume(TokenType::Semicolon, "Expected ';' after return value")?;
        Ok(StmtNode::Return(ReturnStmt { value }))
    }
    
    fn parse_if_stmt(&mut self) -> Result<StmtNode, ParseError> {
        self.consume(TokenType::LParen, "Expected '(' after 'if'")?;
        let condition = self.parse_expression()?;
        self.consume(TokenType::RParen, "Expected ')' after if condition")?;
        
        let then_branch = self.parse_statement()?;
        let else_branch = if self.match_token(TokenType::Else) {
            Some(Box::new(self.parse_statement()?))
        } else {
            None
        };
        
        Ok(StmtNode::If(IfStmt {
            condition,
            then_branch: Box::new(then_branch),
            else_branch,
        }))
    }
    
    fn parse_while_stmt(&mut self) -> Result<StmtNode, ParseError> {
        self.consume(TokenType::LParen, "Expected '(' after 'while'")?;
        let condition = self.parse_expression()?;
        self.consume(TokenType::RParen, "Expected ')' after while condition")?;
        
        let body = self.parse_statement()?;
        
        Ok(StmtNode::While(WhileStmt { condition, body: Box::new(body) }))
    }
    
    fn parse_block(&mut self) -> Result<BlockStmt, ParseError> {
        let mut statements = Vec::new();
        let mut block_iteration_count = 0;
        const MAX_BLOCK_ITERATIONS: usize = 100;
        
        while !self.check(TokenType::RBrace) && !self.is_at_end() {
            block_iteration_count += 1;
            if block_iteration_count > MAX_BLOCK_ITERATIONS {
                return Err(ParseError::Generic {
                    line: 0,
                    column: 0,
                    message: "Maximum block iterations exceeded".to_string(),
                });
            }
            
            // In function bodies, only parse statements, not declarations
            let stmt = self.parse_statement()?;
            statements.push(crate::ast::ASTNode::Stmt(stmt));
            
            // Safety: ensure we're making progress
            if block_iteration_count > 1 && self.current >= self.tokens.len() - 1 {
                break;
            }
        }
        
        self.consume(TokenType::RBrace, "Expected '}' after block")?;
        Ok(BlockStmt { statements })
    }
    
    fn parse_expression(&mut self) -> Result<ExprNode, ParseError> {
        self.parse_assignment()
    }
    
    fn parse_assignment(&mut self) -> Result<ExprNode, ParseError> {
        let expr = self.parse_logical_or()?;
        
        if self.match_token(TokenType::Assign) {
            let op = self.previous().clone();
            let value = self.parse_logical_or()?;
            
            if let ExprNode::Identifier(_) = expr {
                return Ok(ExprNode::Binary(BinaryExpr {
                    left: Box::new(expr),
                    op,
                    right: Box::new(value),
                }));
            }
            
            return Err(ParseError::Generic {
                line: op.line,
                column: op.column,
                message: "Invalid assignment target".to_string(),
            });
        }
        
        Ok(expr)
    }
    
    fn parse_logical_or(&mut self) -> Result<ExprNode, ParseError> {
        let mut expr = self.parse_logical_and()?;
        let mut loop_count = 0;
        const MAX_LOOP_ITERATIONS: usize = 100;
        
        while self.match_token(TokenType::Or) {
            loop_count += 1;
            if loop_count > MAX_LOOP_ITERATIONS {
                return Err(ParseError::Generic {
                    line: 0,
                    column: 0,
                    message: "Maximum logical-or iterations exceeded".to_string(),
                });
            }
            
            let op = self.previous().clone();
            let right = self.parse_logical_and()?;
            expr = ExprNode::Binary(BinaryExpr {
                left: Box::new(expr),
                op,
                right: Box::new(right),
            });
        }
        
        Ok(expr)
    }
    
    fn parse_logical_and(&mut self) -> Result<ExprNode, ParseError> {
        let mut expr = self.parse_equality()?;
        let mut loop_count = 0;
        const MAX_LOOP_ITERATIONS: usize = 100;
        
        while self.match_token(TokenType::And) {
            loop_count += 1;
            if loop_count > MAX_LOOP_ITERATIONS {
                return Err(ParseError::Generic {
                    line: 0,
                    column: 0,
                    message: "Maximum logical-and iterations exceeded".to_string(),
                });
            }
            
            let op = self.previous().clone();
            let right = self.parse_equality()?;
            expr = ExprNode::Binary(BinaryExpr {
                left: Box::new(expr),
                op,
                right: Box::new(right),
            });
        }
        
        Ok(expr)
    }
    
    fn parse_equality(&mut self) -> Result<ExprNode, ParseError> {
        let mut expr = self.parse_comparison()?;
        let mut loop_count = 0;
        const MAX_LOOP_ITERATIONS: usize = 100;
        
        while self.match_token(TokenType::Equal) || self.match_token(TokenType::NotEqual) {
            loop_count += 1;
            if loop_count > MAX_LOOP_ITERATIONS {
                return Err(ParseError::Generic {
                    line: 0,
                    column: 0,
                    message: "Maximum equality iterations exceeded".to_string(),
                });
            }
            
            let op = self.previous().clone();
            let right = self.parse_comparison()?;
            expr = ExprNode::Binary(BinaryExpr {
                left: Box::new(expr),
                op,
                right: Box::new(right),
            });
        }
        
        Ok(expr)
    }
    
    fn parse_comparison(&mut self) -> Result<ExprNode, ParseError> {
        let mut expr = self.parse_term()?;
        let mut loop_count = 0;
        const MAX_LOOP_ITERATIONS: usize = 100;
        
        while self.match_token(TokenType::Less) || self.match_token(TokenType::LessEqual) ||
              self.match_token(TokenType::Greater) || self.match_token(TokenType::GreaterEqual) {
            loop_count += 1;
            if loop_count > MAX_LOOP_ITERATIONS {
                return Err(ParseError::Generic {
                    line: 0,
                    column: 0,
                    message: "Maximum comparison iterations exceeded".to_string(),
                });
            }
            
            let op = self.previous().clone();
            let right = self.parse_term()?;
            expr = ExprNode::Binary(BinaryExpr {
                left: Box::new(expr),
                op,
                right: Box::new(right),
            });
        }
        
        Ok(expr)
    }
    
    fn parse_term(&mut self) -> Result<ExprNode, ParseError> {
        let mut expr = self.parse_factor()?;
        let mut loop_count = 0;
        const MAX_LOOP_ITERATIONS: usize = 100;
        
        while self.match_token(TokenType::Plus) || self.match_token(TokenType::Minus) {
            loop_count += 1;
            if loop_count > MAX_LOOP_ITERATIONS {
                return Err(ParseError::Generic {
                    line: 0,
                    column: 0,
                    message: "Maximum term iterations exceeded".to_string(),
                });
            }
            
            let op = self.previous().clone();
            let right = self.parse_factor()?;
            expr = ExprNode::Binary(BinaryExpr {
                left: Box::new(expr),
                op,
                right: Box::new(right),
            });
        }
        
        Ok(expr)
    }
    
    fn parse_factor(&mut self) -> Result<ExprNode, ParseError> {
        let mut expr = self.parse_unary()?;
        let mut loop_count = 0;
        const MAX_LOOP_ITERATIONS: usize = 100;
        
        while self.match_token(TokenType::Multiply) || self.match_token(TokenType::Divide) ||
              self.match_token(TokenType::Modulo) {
            loop_count += 1;
            if loop_count > MAX_LOOP_ITERATIONS {
                return Err(ParseError::Generic {
                    line: 0,
                    column: 0,
                    message: "Maximum factor iterations exceeded".to_string(),
                });
            }
            
            let op = self.previous().clone();
            let right = self.parse_unary()?;
            expr = ExprNode::Binary(BinaryExpr {
                left: Box::new(expr),
                op,
                right: Box::new(right),
            });
        }
        
        Ok(expr)
    }
    
    fn parse_unary(&mut self) -> Result<ExprNode, ParseError> {
        if self.match_token(TokenType::Minus) || self.match_token(TokenType::Not) {
            let op = self.previous().clone();
            let operand = self.parse_unary()?;
            return Ok(ExprNode::Unary(UnaryExpr {
                op,
                operand: Box::new(operand),
            }));
        }
        
        self.parse_call()
    }
    
    fn parse_call(&mut self) -> Result<ExprNode, ParseError> {
        let mut expr = self.parse_primary()?;
        let mut loop_count = 0;
        const MAX_LOOP_ITERATIONS: usize = 100;
        
        while self.match_token(TokenType::LParen) {
            loop_count += 1;
            if loop_count > MAX_LOOP_ITERATIONS {
                return Err(ParseError::Generic {
                    line: 0,
                    column: 0,
                    message: "Maximum call iterations exceeded".to_string(),
                });
            }
            
            let mut arguments = Vec::new();
            let mut arg_loop_count = 0;
            const MAX_ARG_LOOP_ITERATIONS: usize = 100;
            
            if !self.check(TokenType::RParen) {
                loop {
                    arg_loop_count += 1;
                    if arg_loop_count > MAX_ARG_LOOP_ITERATIONS {
                        return Err(ParseError::Generic {
                            line: 0,
                            column: 0,
                            message: "Maximum argument iterations exceeded".to_string(),
                        });
                    }
                    
                    arguments.push(Box::new(self.parse_expression()?));
                    if !self.match_token(TokenType::Comma) {
                        break;
                    }
                }
            }
            
            self.consume(TokenType::RParen, "Expected ')' after arguments")?;
            expr = ExprNode::Call(CallExpr {
                callee: Box::new(expr),
                arguments,
            });
        }
        
        Ok(expr)
    }
    
    fn parse_primary(&mut self) -> Result<ExprNode, ParseError> {
        if self.match_token(TokenType::LiteralInt) || self.match_token(TokenType::LiteralFloat) ||
           self.match_token(TokenType::LiteralString) || self.match_token(TokenType::LiteralChar) ||
           self.match_token(TokenType::True) || self.match_token(TokenType::False) ||
           self.match_token(TokenType::Null) {
            return Ok(ExprNode::Literal(LiteralExpr {
                value: self.previous().clone(),
            }));
        }
        
        if self.match_token(TokenType::Identifier) {
            return Ok(ExprNode::Identifier(IdentifierExpr {
                name: self.previous().clone(),
            }));
        }
        
        if self.match_token(TokenType::LParen) {
            let expr = self.parse_expression()?;
            self.consume(TokenType::RParen, "Expected ')' after expression")?;
            return Ok(expr);
        }
        
        Err(ParseError::UnexpectedToken(format!("{:?}", self.peek().token_type)))
    }
}