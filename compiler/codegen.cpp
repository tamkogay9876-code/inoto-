#include "codegen.h"
#include <iostream>

namespace inoto {

CodeGenerator::CodeGenerator() : indentLevel(0) {}

void CodeGenerator::indent() {
    indentLevel++;
}

void CodeGenerator::outdent() {
    if (indentLevel > 0) indentLevel--;
}

void CodeGenerator::write(const std::string& str) {
    for (int i = 0; i < indentLevel; i++) {
        output << "    ";
    }
    output << str;
}

void CodeGenerator::writeLine(const std::string& str) {
    write(str);
    output << "\n";
}

std::string CodeGenerator::typeToString(Token type) {
    // Map Inoto types to C++ types
    switch (type.type) {
        case TokenType::TYPE_UINT8: return "uint8_t";
        case TokenType::TYPE_UINT16: return "uint16_t";
        case TokenType::TYPE_UINT32: return "uint32_t";
        case TokenType::TYPE_UINT64: return "uint64_t";
        case TokenType::TYPE_INT8: return "int8_t";
        case TokenType::TYPE_INT16: return "int16_t";
        case TokenType::TYPE_INT32: return "int32_t";
        case TokenType::TYPE_INT64: return "int64_t";
        case TokenType::TYPE_FLOAT32: return "float";
        case TokenType::TYPE_FLOAT64: return "double";
        case TokenType::TYPE_FLOAT: return "float";
        case TokenType::TYPE_DOUBLE: return "double";
        case TokenType::TYPE_BOOL: return "bool";
        case TokenType::TYPE_STRING: return "std::string";
        case TokenType::TYPE_VOID: return "void";
        case TokenType::IDENTIFIER: return type.lexeme; // Custom types
        default: return "auto"; // Fallback
    }
}

std::string CodeGenerator::generateExpr(ExprNode* expr) {
    if (auto* lit = dynamic_cast<LiteralExpr*>(expr)) {
        return lit->value.lexeme;
    }
    else if (auto* ident = dynamic_cast<IdentifierExpr*>(expr)) {
        return ident->name.lexeme;
    }
    else if (auto* binary = dynamic_cast<BinaryExpr*>(expr)) {
        std::string left = generateExpr(binary->left.get());
        std::string right = generateExpr(binary->right.get());
        return "(" + left + " " + binary->op.lexeme + " " + right + ")";
    }
    else if (auto* unary = dynamic_cast<UnaryExpr*>(expr)) {
        std::string operand = generateExpr(unary->operand.get());
        return "(" + unary->op.lexeme + operand + ")";
    }
    else if (auto* call = dynamic_cast<CallExpr*>(expr)) {
        std::string callee = generateExpr(call->callee.get());
        std::string args;
        for (size_t i = 0; i < call->arguments.size(); i++) {
            if (i > 0) args += ", ";
            args += generateExpr(call->arguments[i].get());
        }
        return callee + "(" + args + ")";
    }
    
    return "/* unknown expression */";
}

std::string CodeGenerator::generateStmt(StmtNode* stmt) {
    if (auto* exprStmt = dynamic_cast<ExprStmt*>(stmt)) {
        return generateExpr(exprStmt->expression.get()) + ";";
    }
    else if (auto* retStmt = dynamic_cast<ReturnStmt*>(stmt)) {
        if (retStmt->value) {
            return "return " + generateExpr(retStmt->value.get()) + ";";
        }
        return "return;";
    }
    else if (auto* ifStmt = dynamic_cast<IfStmt*>(stmt)) {
        std::string result = "if (" + generateExpr(ifStmt->condition.get()) + ") {\n";
        indent();
        result += generateStmt(ifStmt->thenBranch.get()) + "\n";
        outdent();
        result += "}";
        
        if (ifStmt->elseBranch) {
            result += " else {\n";
            indent();
            result += generateStmt(ifStmt->elseBranch.get()) + "\n";
            outdent();
            result += "}";
        }
        
        return result;
    }
    else if (auto* whileStmt = dynamic_cast<WhileStmt*>(stmt)) {
        std::string result = "while (" + generateExpr(whileStmt->condition.get()) + ") {\n";
        indent();
        result += generateStmt(whileStmt->body.get()) + "\n";
        outdent();
        result += "}";
        return result;
    }
    else if (auto* block = dynamic_cast<BlockStmt*>(stmt)) {
        std::string result;
        for (const auto& s : block->statements) {
            if (auto* decl = dynamic_cast<DeclNode*>(s.get())) {
                result += generateDecl(decl) + "\n";
            } else {
                result += generateStmt(s.get()) + "\n";
            }
        }
        return result;
    }
    
    return "/* unknown statement */";
}

std::string CodeGenerator::generateDecl(DeclNode* decl) {
    if (auto* varDecl = dynamic_cast<VarDecl*>(decl)) {
        std::string type = typeToString(varDecl->type);
        std::string result = type + " " + varDecl->name.lexeme;
        
        if (varDecl->initializer) {
            result += " = " + generateExpr(varDecl->initializer.get());
        }
        
        return result + ";";
    }
    else if (auto* funcDecl = dynamic_cast<FuncDecl*>(decl)) {
        std::string returnType = typeToString(funcDecl->returnType);
        std::string result = returnType + " " + funcDecl->name.lexeme + "(";
        
        // Parameters
        for (size_t i = 0; i < funcDecl->parameters.size(); i++) {
            if (i > 0) result += ", ";
            result += typeToString(funcDecl->parameters[i]->type) + " " + 
                      funcDecl->parameters[i]->name.lexeme;
        }
        
        result += ") {\n";
        indent();
        
        // Function body
        for (const auto& stmt : funcDecl->body->statements) {
            if (auto* innerDecl = dynamic_cast<DeclNode*>(stmt.get())) {
                writeLine(generateDecl(innerDecl));
            } else {
                writeLine(generateStmt(stmt.get()));
            }
        }
        
        outdent();
        result += output.str() + "}";
        output.str(""); // Clear output for next use
        return result;
    }
    else if (auto* structDecl = dynamic_cast<StructDecl*>(decl)) {
        std::string result = "struct " + structDecl->name.lexeme + " {\n";
        indent();
        
        for (const auto& field : structDecl->fields) {
            writeLine(typeToString(field->type) + " " + field->name.lexeme + ";");
        }
        
        outdent();
        result += output.str() + "};";
        output.str("");
        return result;
    }
    else if (auto* useDecl = dynamic_cast<UseDecl*>(decl)) {
        return "#include \"" + useDecl->moduleName.lexeme + ".h\"";
    }
    
    return "/* unknown declaration */";
}

std::string CodeGenerator::generate(Program* program) {
    // Write C++ headers
    writeLine("#include <stdint.h>");
    writeLine("#include <string>");
    writeLine("#include <iostream>");
    writeLine("");
    
    // Generate all declarations
    for (const auto& decl : program->declarations) {
        writeLine(generateDecl(decl.get()));
        writeLine("");
    }
    
    return output.str();
}

} // namespace inoto