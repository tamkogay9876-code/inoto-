#ifndef INOTO_CODEGEN_H
#define INOTO_CODEGEN_H

#include "ast.h"
#include <string>
#include <sstream>

namespace inoto {

class CodeGenerator {
private:
    std::ostringstream output;
    int indentLevel;
    
    void indent();
    void outdent();
    void write(const std::string& str);
    void writeLine(const std::string& str);
    
    std::string typeToString(Token type);
    std::string generateExpr(ExprNode* expr);
    std::string generateStmt(StmtNode* stmt);
    std::string generateDecl(DeclNode* decl);
    
public:
    CodeGenerator();
    std::string generate(Program* program);
};

} // namespace inoto

#endif // INOTO_CODEGEN_H