#include "lexer.h"
#include "parser.h"
#include "codegen.h"
#include <iostream>
#include <fstream>
#include <filesystem>

namespace inoto {

class InotoCompiler {
public:
    bool compile(const std::string& inputFile, const std::string& outputFile) {
        try {
            // Read input file
            std::string source = readFile(inputFile);
            if (source.empty()) {
                std::cerr << "Error: Could not read input file: " << inputFile << std::endl;
                return false;
            }
            
            std::cout << "Compiling: " << inputFile << std::endl;
            
            // Lexical analysis
            std::cout << "Lexical analysis..." << std::endl;
            Lexer lexer(source);
            std::vector<Token> tokens = lexer.tokenize();
            
            // Print tokens for debugging
            if (debugMode) {
                std::cout << "Tokens:" << std::endl;
                for (const auto& token : tokens) {
                    std::cout << "  " << token.toString() << std::endl;
                }
            }
            
            // Parsing
            std::cout << "Parsing..." << std::endl;
            Parser parser(tokens);
            std::unique_ptr<Program> program = parser.parse();
            
            if (!program) {
                std::cerr << "Error: Parsing failed" << std::endl;
                return false;
            }
            
            // Print AST for debugging
            if (debugMode) {
                std::cout << "AST:" << std::endl;
                std::cout << program->toString() << std::endl;
            }
            
            // Code generation
            std::cout << "Code generation..." << std::endl;
            CodeGenerator codegen;
            std::string outputCode = codegen.generate(program.get());
            
            // Write output file
            std::cout << "Writing output: " << outputFile << std::endl;
            writeFile(outputFile, outputCode);
            
            std::cout << "Compilation successful!" << std::endl;
            return true;
            
        } catch (const std::exception& e) {
            std::cerr << "Compilation error: " << e.what() << std::endl;
            return false;
        }
    }
    
    void setDebugMode(bool debug) {
        debugMode = debug;
    }
    
private:
    bool debugMode = false;
    
    std::string readFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            return "";
        }
        
        std::stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }
    
    bool writeFile(const std::string& filename, const std::string& content) {
        std::ofstream file(filename);
        if (!file.is_open()) {
            return false;
        }
        
        file << content;
        return true;
    }
};

} // namespace inoto

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "Inoto Compiler - Bootstrap Version" << std::endl;
        std::cout << "Usage: inotoc <input.ki> <output.cpp> [--debug]" << std::endl;
        std::cout << "" << std::endl;
        std::cout << "Options:" << std::endl;
        std::cout << "  --debug    Enable debug output (tokens, AST)" << std::endl;
        return 1;
    }
    
    std::string inputFile = argv[1];
    std::string outputFile = argv[2];
    bool debugMode = false;
    
    // Parse optional arguments
    for (int i = 3; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--debug") {
            debugMode = true;
        }
    }
    
    inoto::InotoCompiler compiler;
    compiler.setDebugMode(debugMode);
    
    bool success = compiler.compile(inputFile, outputFile);
    
    return success ? 0 : 1;
}