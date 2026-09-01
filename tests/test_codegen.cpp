#include "../compiler/codegen.h"
#include "../compiler/parser.h"
#include <iostream>
#include <cassert>

using namespace inoto;

void testBasicCodeGeneration() {
    std::string source = "func main() -> void { return; }";
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    Parser parser(tokens);
    std::unique_ptr<Program> program = parser.parse();
    
    CodeGenerator codegen;
    std::string output = codegen.generate(program.get());
    
    // Check that output contains expected C++ code
    assert(output.find("void main()") != std::string::npos);
    assert(output.find("return;") != std::string::npos);
    assert(output.find("#include") != std::string::npos);
    
    std::cout << "✓ testBasicCodeGeneration passed" << std::endl;
    std::cout << "Generated code:\n" << output << std::endl;
}

void testFunctionWithReturn() {
    std::string source = "func add(uint32 a, uint32 b) -> uint32 { return a + b; }";
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    Parser parser(tokens);
    std::unique_ptr<Program> program = parser.parse();
    
    CodeGenerator codegen;
    std::string output = codegen.generate(program.get());
    
    // Check that output contains function signature and return
    assert(output.find("uint32_t add") != std::string::npos);
    assert(output.find("uint32_t a") != std::string::npos);
    assert(output.find("uint32_t b") != std::string::npos);
    assert(output.find("return") != std::string::npos);
    
    std::cout << "✓ testFunctionWithReturn passed" << std::endl;
    std::cout << "Generated code:\n" << output << std::endl;
}

void testVariableDeclaration() {
    std::string source = "func main() -> void { uint32 x = 42; }";
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    Parser parser(tokens);
    std::unique_ptr<Program> program = parser.parse();
    
    CodeGenerator codegen;
    std::string output = codegen.generate(program.get());
    
    // Check that output contains variable declaration
    assert(output.find("uint32_t x") != std::string::npos);
    assert(output.find("42") != std::string::npos);
    
    std::cout << "✓ testVariableDeclaration passed" << std::endl;
    std::cout << "Generated code:\n" << output << std::endl;
}

void testStructGeneration() {
    std::string source = "struct Point { uint32 x; uint32 y; }";
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    Parser parser(tokens);
    std::unique_ptr<Program> program = parser.parse();
    
    CodeGenerator codegen;
    std::string output = codegen.generate(program.get());
    
    // Check that output contains struct definition
    assert(output.find("struct Point") != std::string::npos);
    assert(output.find("uint32_t x") != std::string::npos);
    assert(output.find("uint32_t y") != std::string::npos);
    
    std::cout << "✓ testStructGeneration passed" << std::endl;
    std::cout << "Generated code:\n" << output << std::endl;
}

void testComplexProgram() {
    std::string source = R"(
use std;

func add(uint32 a, uint32 b) -> uint32 {
    return a + b;
}

func main() -> void {
    uint32 x = 10;
    uint32 y = 20;
    uint32 result = add(x, y);
}
)";
    
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    Parser parser(tokens);
    std::unique_ptr<Program> program = parser.parse();
    
    CodeGenerator codegen;
    std::string output = codegen.generate(program.get());
    
    // Check that output contains all components
    assert(output.find("#include") != std::string::npos);
    assert(output.find("uint32_t add") != std::string::npos);
    assert(output.find("void main") != std::string::npos);
    assert(output.find("uint32_t x") != std::string::npos);
    assert(output.find("uint32_t y") != std::string::npos);
    assert(output.find("uint32_t result") != std::string::npos);
    
    std::cout << "✓ testComplexProgram passed" << std::endl;
    std::cout << "Generated code:\n" << output << std::endl;
}

int main() {
    std::cout << "Running Code Generator Tests..." << std::endl;
    
    try {
        testBasicCodeGeneration();
        testFunctionWithReturn();
        testVariableDeclaration();
        testStructGeneration();
        testComplexProgram();
        
        std::cout << "\n✅ All code generator tests passed!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "❌ Test failed: " << e.what() << std::endl;
        return 1;
    }
}