#include "../compiler/parser.h"
#include <iostream>
#include <cassert>

using namespace inoto;

void testSimpleFunction() {
    std::string source = "func main() -> void { return; }";
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    Parser parser(tokens);
    std::unique_ptr<Program> program = parser.parse();
    
    assert(program != nullptr);
    assert(program->declarations.size() >= 1);
    
    auto* funcDecl = dynamic_cast<FuncDecl*>(program->declarations[0].get());
    assert(funcDecl != nullptr);
    assert(funcDecl->name.lexeme == "main");
    assert(funcDecl->returnType.lexeme == "void");
    
    std::cout << "✓ testSimpleFunction passed" << std::endl;
}

void testFunctionWithParams() {
    std::string source = "func add(uint32 a, uint32 b) -> uint32 { return a + b; }";
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    Parser parser(tokens);
    std::unique_ptr<Program> program = parser.parse();
    
    assert(program != nullptr);
    assert(program->declarations.size() >= 1);
    
    auto* funcDecl = dynamic_cast<FuncDecl*>(program->declarations[0].get());
    assert(funcDecl != nullptr);
    assert(funcDecl->name.lexeme == "add");
    assert(funcDecl->parameters.size() == 2);
    assert(funcDecl->parameters[0]->name.lexeme == "a");
    assert(funcDecl->parameters[1]->name.lexeme == "b");
    
    std::cout << "✓ testFunctionWithParams passed" << std::endl;
}

void testVariableDeclaration() {
    std::string source = "uint32 x = 42;";
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    Parser parser(tokens);
    std::unique_ptr<Program> program = parser.parse();
    
    assert(program != nullptr);
    assert(program->declarations.size() >= 1);
    
    auto* varDecl = dynamic_cast<VarDecl*>(program->declarations[0].get());
    assert(varDecl != nullptr);
    assert(varDecl->name.lexeme == "x");
    assert(varDecl->type.lexeme == "uint32");
    assert(varDecl->initializer != nullptr);
    
    std::cout << "✓ testVariableDeclaration passed" << std::endl;
}

void testStructDeclaration() {
    std::string source = "struct Point { uint32 x; uint32 y; }";
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    Parser parser(tokens);
    std::unique_ptr<Program> program = parser.parse();
    
    assert(program != nullptr);
    assert(program->declarations.size() >= 1);
    
    auto* structDecl = dynamic_cast<StructDecl*>(program->declarations[0].get());
    assert(structDecl != nullptr);
    assert(structDecl->name.lexeme == "Point");
    assert(structDecl->fields.size() == 2);
    assert(structDecl->fields[0]->name.lexeme == "x");
    assert(structDecl->fields[1]->name.lexeme == "y");
    
    std::cout << "✓ testStructDeclaration passed" << std::endl;
}

void testIfStatement() {
    std::string source = "func test() -> void { if (true) { return; } }";
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    Parser parser(tokens);
    std::unique_ptr<Program> program = parser.parse();
    
    assert(program != nullptr);
    assert(program->declarations.size() >= 1);
    
    auto* funcDecl = dynamic_cast<FuncDecl*>(program->declarations[0].get());
    assert(funcDecl != nullptr);
    assert(funcDecl->body->statements.size() >= 1);
    
    auto* ifStmt = dynamic_cast<IfStmt*>(funcDecl->body->statements[0].get());
    assert(ifStmt != nullptr);
    
    std::cout << "✓ testIfStatement passed" << std::endl;
}

void testWhileStatement() {
    std::string source = "func test() -> void { while (true) { break; } }";
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    Parser parser(tokens);
    std::unique_ptr<Program> program = parser.parse();
    
    assert(program != nullptr);
    assert(program->declarations.size() >= 1);
    
    auto* funcDecl = dynamic_cast<FuncDecl*>(program->declarations[0].get());
    assert(funcDecl != nullptr);
    assert(funcDecl->body->statements.size() >= 1);
    
    auto* whileStmt = dynamic_cast<WhileStmt*>(funcDecl->body->statements[0].get());
    assert(whileStmt != nullptr);
    
    std::cout << "✓ testWhileStatement passed" << std::endl;
}

void testBinaryExpression() {
    std::string source = "func test() -> uint32 { return 1 + 2 * 3; }";
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    Parser parser(tokens);
    std::unique_ptr<Program> program = parser.parse();
    
    assert(program != nullptr);
    assert(program->declarations.size() >= 1);
    
    auto* funcDecl = dynamic_cast<FuncDecl*>(program->declarations[0].get());
    assert(funcDecl != nullptr);
    
    auto* retStmt = dynamic_cast<ReturnStmt*>(funcDecl->body->statements[0].get());
    assert(retStmt != nullptr);
    assert(retStmt->value != nullptr);
    
    auto* binaryExpr = dynamic_cast<BinaryExpr*>(retStmt->value.get());
    assert(binaryExpr != nullptr);
    assert(binaryExpr->op.lexeme == "+");
    
    std::cout << "✓ testBinaryExpression passed" << std::endl;
}

void testFunctionCall() {
    std::string source = "func test() -> void { add(1, 2); }";
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    Parser parser(tokens);
    std::unique_ptr<Program> program = parser.parse();
    
    assert(program != nullptr);
    assert(program->declarations.size() >= 1);
    
    auto* funcDecl = dynamic_cast<FuncDecl*>(program->declarations[0].get());
    assert(funcDecl != nullptr);
    
    auto* exprStmt = dynamic_cast<ExprStmt*>(funcDecl->body->statements[0].get());
    assert(exprStmt != nullptr);
    
    auto* callExpr = dynamic_cast<CallExpr*>(exprStmt->expression.get());
    assert(callExpr != nullptr);
    assert(callExpr->arguments.size() == 2);
    
    std::cout << "✓ testFunctionCall passed" << std::endl;
}

int main() {
    std::cout << "Running Parser Tests..." << std::endl;
    
    try {
        testSimpleFunction();
        testFunctionWithParams();
        testVariableDeclaration();
        testStructDeclaration();
        testIfStatement();
        testWhileStatement();
        testBinaryExpression();
        testFunctionCall();
        
        std::cout << "\n✅ All parser tests passed!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "❌ Test failed: " << e.what() << std::endl;
        return 1;
    }
}