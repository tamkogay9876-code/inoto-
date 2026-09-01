#include "../compiler/lexer.h"
#include <iostream>
#include <cassert>

using namespace inoto;

void testBasicTokens() {
    std::string source = "func main() -> void { return; }";
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    
    // Expected tokens: FUNC, IDENTIFIER(main), LPAREN, RPAREN, ARROW, VOID, LBRACE, RETURN, SEMICOLON, RBRACE, EOF
    assert(tokens.size() >= 11);
    assert(tokens[0].type == TokenType::KW_FUNC);
    assert(tokens[1].type == TokenType::IDENTIFIER);
    assert(tokens[1].lexeme == "main");
    assert(tokens[2].type == TokenType::LPAREN);
    assert(tokens[3].type == TokenType::RPAREN);
    assert(tokens[4].type == TokenType::OP_ARROW);
    assert(tokens[5].type == TokenType::TYPE_VOID);
    assert(tokens[6].type == TokenType::LBRACE);
    assert(tokens[7].type == TokenType::KW_RETURN);
    assert(tokens[8].type == TokenType::SEMICOLON);
    assert(tokens[9].type == TokenType::RBRACE);
    assert(tokens[10].type == TokenType::EOF);
    
    std::cout << "✓ testBasicTokens passed" << std::endl;
}

void testNumbers() {
    std::string source = "42 3.14 -123";
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    
    assert(tokens.size() >= 4);
    assert(tokens[0].type == TokenType::LITERAL_INT);
    assert(tokens[0].lexeme == "42");
    assert(tokens[1].type == TokenType::LITERAL_FLOAT);
    assert(tokens[1].lexeme == "3.14");
    assert(tokens[2].type == TokenType::OP_MINUS);
    assert(tokens[3].type == TokenType::LITERAL_INT);
    assert(tokens[3].lexeme == "123");
    
    std::cout << "✓ testNumbers passed" << std::endl;
}

void testStrings() {
    std::string source = "\"hello\" 'c'";
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    
    assert(tokens.size() >= 3);
    assert(tokens[0].type == TokenType::LITERAL_STRING);
    assert(tokens[0].lexeme == "\"hello\"");
    assert(tokens[1].type == TokenType::LITERAL_CHAR);
    assert(tokens[1].lexeme == "'c'");
    
    std::cout << "✓ testStrings passed" << std::endl;
}

void testOperators() {
    std::string source = "+ - * / % = == != < > <= >= && || ! ->";
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    
    assert(tokens.size() >= 16);
    assert(tokens[0].type == TokenType::OP_PLUS);
    assert(tokens[1].type == TokenType::OP_MINUS);
    assert(tokens[2].type == TokenType::OP_MULTIPLY);
    assert(tokens[3].type == TokenType::OP_DIVIDE);
    assert(tokens[4].type == TokenType::OP_MODULO);
    assert(tokens[5].type == TokenType::OP_ASSIGN);
    assert(tokens[6].type == TokenType::OP_EQUAL);
    assert(tokens[7].type == TokenType::OP_NOT_EQUAL);
    assert(tokens[8].type == TokenType::OP_LESS);
    assert(tokens[9].type == TokenType::OP_GREATER);
    assert(tokens[10].type == TokenType::OP_LESS_EQUAL);
    assert(tokens[11].type == TokenType::OP_GREATER_EQUAL);
    assert(tokens[12].type == TokenType::OP_AND);
    assert(tokens[13].type == TokenType::OP_OR);
    assert(tokens[14].type == TokenType::OP_NOT);
    assert(tokens[15].type == TokenType::OP_ARROW);
    
    std::cout << "✓ testOperators passed" << std::endl;
}

void testComments() {
    std::string source = "// comment\n42 /* multi\nline */ 43";
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    
    // Comments should be skipped, only numbers should remain
    assert(tokens.size() >= 3);
    assert(tokens[0].type == TokenType::LITERAL_INT);
    assert(tokens[0].lexeme == "42");
    assert(tokens[1].type == TokenType::LITERAL_INT);
    assert(tokens[1].lexeme == "43");
    
    std::cout << "✓ testComments passed" << std::endl;
}

void testKeywords() {
    std::string source = "func struct return if else for while use hyper_pointer const true false null";
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    
    assert(tokens.size() >= 14);
    assert(tokens[0].type == TokenType::KW_FUNC);
    assert(tokens[1].type == TokenType::KW_STRUCT);
    assert(tokens[2].type == TokenType::KW_RETURN);
    assert(tokens[3].type == TokenType::KW_IF);
    assert(tokens[4].type == TokenType::KW_ELSE);
    assert(tokens[5].type == TokenType::KW_FOR);
    assert(tokens[6].type == TokenType::KW_WHILE);
    assert(tokens[7].type == TokenType::KW_USE);
    assert(tokens[8].type == TokenType::KW_HYPER_POINTER);
    assert(tokens[9].type == TokenType::KW_CONST);
    assert(tokens[10].type == TokenType::KW_TRUE);
    assert(tokens[11].type == TokenType::KW_FALSE);
    assert(tokens[12].type == TokenType::KW_NULL);
    
    std::cout << "✓ testKeywords passed" << std::endl;
}

void testTypes() {
    std::string source = "uint8 uint16 uint32 uint64 int8 int16 int32 int64 float32 float64 float double bool string void";
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    
    assert(tokens.size() >= 16);
    assert(tokens[0].type == TokenType::TYPE_UINT8);
    assert(tokens[1].type == TokenType::TYPE_UINT16);
    assert(tokens[2].type == TokenType::TYPE_UINT32);
    assert(tokens[3].type == TokenType::TYPE_UINT64);
    assert(tokens[4].type == TokenType::TYPE_INT8);
    assert(tokens[5].type == TokenType::TYPE_INT16);
    assert(tokens[6].type == TokenType::TYPE_INT32);
    assert(tokens[7].type == TokenType::TYPE_INT64);
    assert(tokens[8].type == TokenType::TYPE_FLOAT32);
    assert(tokens[9].type == TokenType::TYPE_FLOAT64);
    assert(tokens[10].type == TokenType::TYPE_FLOAT);
    assert(tokens[11].type == TokenType::TYPE_DOUBLE);
    assert(tokens[12].type == TokenType::TYPE_BOOL);
    assert(tokens[13].type == TokenType::TYPE_STRING);
    assert(tokens[14].type == TokenType::TYPE_VOID);
    
    std::cout << "✓ testTypes passed" << std::endl;
}

int main() {
    std::cout << "Running Lexer Tests..." << std::endl;
    
    try {
        testBasicTokens();
        testNumbers();
        testStrings();
        testOperators();
        testComments();
        testKeywords();
        testTypes();
        
        std::cout << "\n✅ All lexer tests passed!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "❌ Test failed: " << e.what() << std::endl;
        return 1;
    }
}