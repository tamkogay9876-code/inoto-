#include "ast.h"
#include <sstream>

namespace inoto {

// Expression nodes
std::string LiteralExpr::toString() const {
    std::ostringstream oss;
    oss << "LiteralExpr{" << value.lexeme << "}";
    return oss.str();
}

std::string IdentifierExpr::toString() const {
    std::ostringstream oss;
    oss << "IdentifierExpr{" << name.lexeme << "}";
    return oss.str();
}

std::string BinaryExpr::toString() const {
    std::ostringstream oss;
    oss << "BinaryExpr{" << left->toString() << " " << op.lexeme << " " << right->toString() << "}";
    return oss.str();
}

std::string UnaryExpr::toString() const {
    std::ostringstream oss;
    oss << "UnaryExpr{" << op.lexeme << " " << operand->toString() << "}";
    return oss.str();
}

std::string CallExpr::toString() const {
    std::ostringstream oss;
    oss << "CallExpr{" << callee->toString() << "(";
    for (size_t i = 0; i < arguments.size(); i++) {
        if (i > 0) oss << ", ";
        oss << arguments[i]->toString();
    }
    oss << ")}";
    return oss.str();
}

// Statement nodes
std::string ExprStmt::toString() const {
    std::ostringstream oss;
    oss << "ExprStmt{" << expression->toString() << ";}";
    return oss.str();
}

std::string ReturnStmt::toString() const {
    std::ostringstream oss;
    oss << "ReturnStmt{return ";
    if (value) oss << value->toString();
    oss << ";}";
    return oss.str();
}

std::string IfStmt::toString() const {
    std::ostringstream oss;
    oss << "IfStmt{if (" << condition->toString() << ") " << thenBranch->toString();
    if (elseBranch) {
        oss << " else " << elseBranch->toString();
    }
    oss << "}";
    return oss.str();
}

std::string WhileStmt::toString() const {
    std::ostringstream oss;
    oss << "WhileStmt{while (" << condition->toString() << ") " << body->toString() << "}";
    return oss.str();
}

std::string BlockStmt::toString() const {
    std::ostringstream oss;
    oss << "BlockStmt{";
    for (const auto& stmt : statements) {
        oss << stmt->toString() << " ";
    }
    oss << "}";
    return oss.str();
}

// Declaration nodes
std::string VarDecl::toString() const {
    std::ostringstream oss;
    oss << "VarDecl{" << type.lexeme << " " << name.lexeme;
    if (initializer) {
        oss << " = " << initializer->toString();
    }
    oss << ";}";
    return oss.str();
}

std::string FuncDecl::toString() const {
    std::ostringstream oss;
    oss << "FuncDecl{" << returnType.lexeme << " " << name.lexeme << "(";
    for (size_t i = 0; i < parameters.size(); i++) {
        if (i > 0) oss << ", ";
        oss << parameters[i]->toString();
    }
    oss << ") " << body->toString() << "}";
    return oss.str();
}

std::string StructDecl::toString() const {
    std::ostringstream oss;
    oss << "StructDecl{struct " << name.lexeme << " {";
    for (const auto& field : fields) {
        oss << field->toString() << " ";
    }
    oss << "}}";
    return oss.str();
}

std::string UseDecl::toString() const {
    std::ostringstream oss;
    oss << "UseDecl{use " << moduleName.lexeme << ";}";
    return oss.str();
}

// Program node
std::string Program::toString() const {
    std::ostringstream oss;
    oss << "Program{\n";
    for (const auto& decl : declarations) {
        oss << "  " << decl->toString() << "\n";
    }
    oss << "}";
    return oss.str();
}

} // namespace inoto