use crate::ast::*;
use crate::token::TokenType;
use std::fmt::Write;

pub struct CodeGenerator {
    output: String,
    indent_level: usize,
}

impl CodeGenerator {
    pub fn new() -> Self {
        Self {
            output: String::new(),
            indent_level: 0,
        }
    }
    
    pub fn generate(&mut self, program: &Program) -> String {
        // Write C++ headers
        writeln!(self.output, "#include <stdint.h>").unwrap();
        writeln!(self.output, "#include <string>").unwrap();
        writeln!(self.output, "#include <iostream>").unwrap();
        writeln!(self.output, "#include <vector>").unwrap();
        writeln!(self.output, "").unwrap();
        
        // Generate all declarations
        for decl in &program.declarations {
            self.generate_decl(decl);
            writeln!(self.output).unwrap();
        }
        
        self.output.clone()
    }
    
    fn indent(&mut self) {
        self.indent_level += 1;
    }
    
    fn outdent(&mut self) {
        if self.indent_level > 0 {
            self.indent_level -= 1;
        }
    }
    
    fn write_indent(&mut self) {
        for _ in 0..self.indent_level {
            write!(self.output, "    ").unwrap();
        }
    }
    
    fn get_indent(&self) -> String {
        "    ".repeat(self.indent_level)
    }
    
    fn generate_decl(&mut self, decl: &DeclNode) {
        match decl {
            DeclNode::Var(var_decl) => self.generate_var_decl(var_decl),
            DeclNode::Func(func_decl) => self.generate_func_decl(func_decl),
            DeclNode::Struct(struct_decl) => self.generate_struct_decl(struct_decl),
            DeclNode::Use(use_decl) => self.generate_use_decl(use_decl),
        }
    }
    
    fn generate_var_decl(&mut self, var_decl: &VarDecl) {
        let c_type = self.inoto_type_to_cpp(&var_decl.var_type.token_type).to_string();
        let var_name = var_decl.name.lexeme.clone();
        
        if let Some(ref init) = var_decl.initializer {
            let init_expr = self.generate_expr(init);
            writeln!(self.output, "{} {} = {};", c_type, var_name, init_expr).unwrap();
        } else {
            writeln!(self.output, "{} {};", c_type, var_name).unwrap();
        }
    }
    
    fn generate_func_decl(&mut self, func_decl: &FuncDecl) {
        let return_type = self.inoto_type_to_cpp(&func_decl.return_type.token_type).to_string();
        write!(self.output, "{} {}(", return_type, func_decl.name.lexeme).unwrap();
        
        // Parameters
        for (i, param) in func_decl.parameters.iter().enumerate() {
            if i > 0 {
                write!(self.output, ", ").unwrap();
            }
            let param_type = self.inoto_type_to_cpp(&param.var_type.token_type).to_string();
            write!(self.output, "{} {}", param_type, param.name.lexeme).unwrap();
        }
        
        writeln!(self.output, ") {{").unwrap();
        self.indent();
        
        // Function body
        for stmt in &func_decl.body.statements {
            match stmt {
                crate::ast::ASTNode::Stmt(stmt_node) => self.generate_stmt(stmt_node),
                crate::ast::ASTNode::Expr(expr_node) => {
                    let expr_str = self.generate_expr(expr_node);
                    writeln!(self.output, "{};", expr_str).unwrap();
                }
                crate::ast::ASTNode::Decl(decl_node) => self.generate_decl(decl_node),
            }
        }
        
        self.outdent();
        writeln!(self.output, "}}").unwrap();
    }
    
    fn generate_struct_decl(&mut self, struct_decl: &StructDecl) {
        writeln!(self.output, "struct {} {{", struct_decl.name.lexeme).unwrap();
        self.indent();
        
        for field in &struct_decl.fields {
            let field_type = self.inoto_type_to_cpp(&field.var_type.token_type).to_string();
            let field_name = field.name.lexeme.clone();
            let indent_str = self.get_indent();
            writeln!(self.output, "{}{} {};", indent_str, field_type, field_name).unwrap();
        }
        
        self.outdent();
        writeln!(self.output, "}};").unwrap();
    }
    
    fn generate_use_decl(&mut self, use_decl: &UseDecl) {
        writeln!(self.output, "#include \"{}.h\"", use_decl.module_name.lexeme).unwrap();
    }
    
    fn generate_stmt(&mut self, stmt: &StmtNode) {
        match stmt {
            StmtNode::Expr(expr_stmt) => self.generate_expr_stmt(expr_stmt),
            StmtNode::Return(ret_stmt) => self.generate_return_stmt(ret_stmt),
            StmtNode::If(if_stmt) => self.generate_if_stmt(if_stmt),
            StmtNode::While(while_stmt) => self.generate_while_stmt(while_stmt),
            StmtNode::Block(block_stmt) => self.generate_block_stmt(block_stmt),
        }
    }
    
    fn generate_expr_stmt(&mut self, expr_stmt: &ExprStmt) {
        self.write_indent();
        writeln!(self.output, "{};", self.generate_expr(&expr_stmt.expression)).unwrap();
    }
    
    fn generate_return_stmt(&mut self, ret_stmt: &ReturnStmt) {
        self.write_indent();
        if let Some(ref value) = ret_stmt.value {
            writeln!(self.output, "return {};", self.generate_expr(value)).unwrap();
        } else {
            writeln!(self.output, "return;").unwrap();
        }
    }
    
    fn generate_if_stmt(&mut self, if_stmt: &IfStmt) {
        self.write_indent();
        writeln!(self.output, "if ({}) {{", self.generate_expr(&if_stmt.condition)).unwrap();
        self.indent();
        self.generate_stmt(&if_stmt.then_branch);
        self.outdent();
        
        if let Some(ref else_branch) = if_stmt.else_branch {
            self.write_indent();
            writeln!(self.output, "}} else {{").unwrap();
            self.indent();
            self.generate_stmt(else_branch);
            self.outdent();
        }
        
        self.write_indent();
        writeln!(self.output, "}}").unwrap();
    }
    
    fn generate_while_stmt(&mut self, while_stmt: &WhileStmt) {
        self.write_indent();
        writeln!(self.output, "while ({}) {{", self.generate_expr(&while_stmt.condition)).unwrap();
        self.indent();
        self.generate_stmt(&while_stmt.body);
        self.outdent();
        self.write_indent();
        writeln!(self.output, "}}").unwrap();
    }
    
    fn generate_block_stmt(&mut self, block_stmt: &BlockStmt) {
        for stmt in &block_stmt.statements {
            match stmt {
                crate::ast::ASTNode::Stmt(stmt_node) => self.generate_stmt(stmt_node),
                crate::ast::ASTNode::Expr(expr_node) => {
                    let expr_str = self.generate_expr(expr_node);
                    writeln!(self.output, "{};", expr_str).unwrap();
                }
                crate::ast::ASTNode::Decl(decl_node) => self.generate_decl(decl_node),
            }
        }
    }
    
    fn generate_expr(&self, expr: &ExprNode) -> String {
        match expr {
            ExprNode::Literal(lit) => lit.value.lexeme.clone(),
            ExprNode::Identifier(ident) => ident.name.lexeme.clone(),
            ExprNode::Binary(binary) => {
                format!("({} {} {})", 
                    self.generate_expr(&binary.left), 
                    binary.op.lexeme, 
                    self.generate_expr(&binary.right))
            }
            ExprNode::Unary(unary) => {
                format!("({}{})", unary.op.lexeme, self.generate_expr(&unary.operand))
            }
            ExprNode::Call(call) => {
                let mut result = format!("{}(", self.generate_expr(&call.callee));
                for (i, arg) in call.arguments.iter().enumerate() {
                    if i > 0 {
                        result.push_str(", ");
                    }
                    result.push_str(&self.generate_expr(arg));
                }
                result.push_str(")");
                result
            }
        }
    }
    
    fn inoto_type_to_cpp(&self, token_type: &TokenType) -> &str {
        match token_type {
            TokenType::Uint8 => "uint8_t",
            TokenType::Uint16 => "uint16_t",
            TokenType::Uint32 => "uint32_t",
            TokenType::Uint64 => "uint64_t",
            TokenType::Int8 => "int8_t",
            TokenType::Int16 => "int16_t",
            TokenType::Int32 => "int32_t",
            TokenType::Int64 => "int64_t",
            TokenType::Float32 => "float",
            TokenType::Float64 => "double",
            TokenType::Float => "float",
            TokenType::Double => "double",
            TokenType::Bool => "bool",
            TokenType::String => "std::string",
            TokenType::Void => "void",
            TokenType::Identifier => "auto", // Fallback for custom types
            _ => "auto",
        }
    }
}