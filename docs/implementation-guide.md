# Hướng dẫn Implementation Inoto

Tài liệu kỹ thuật chi tiết về việc implement ngôn ngữ Inoto.

## Architecture Overview

```
┌─────────────────────────────────────────────────────┐
│                  User Code (.ki)                     │
└────────────────────┬────────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────────┐
│              Lexer/Tokenizer                         │
│  - Tokenization                                      │
│  - Keyword recognition                               │
│  - Comment handling                                  │
└────────────────────┬────────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────────┐
│                  Parser                               │
│  - AST construction                                  │
│  - Syntax validation                                 │
│  - Error recovery                                    │
└────────────────────┬────────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────────┐
│                   AST                                 │
│  - Abstract Syntax Tree                              │
│  - Semantic analysis                                │
│  - Type checking                                     │
└────────────────────┬────────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────────┐
│              Code Generator                          │
│  - C++ code generation (current)                    │
│  - Machine code generation (future)                  │
│  - Optimization passes                               │
└────────────────────┬────────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────────┐
│              Output (.cpp / .ko)                     │
└────────────────────┬────────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────────┐
│                 Runtime                              │
│  - Memory management                                 │
│  - I/O operations                                    │
│  - Standard library                                  │
└─────────────────────────────────────────────────────┘
```

## Component Details

### 1. Lexer/Tokenizer

**File:** `compiler/lexer.h`, `compiler/lexer.cpp`

**Responsibilities:**
- Convert source code into tokens
- Handle keywords, identifiers, literals, operators
- Skip comments and whitespace
- Track line and column numbers for error reporting

**Key Classes:**
```cpp
class Lexer {
    std::string source;
    size_t position;
    size_t line;
    size_t column;
    
    Token identifier();    // Parse identifiers and keywords
    Token number();        // Parse numeric literals
    Token string();        // Parse string literals
    Token character();     // Parse character literals
};
```

**Token Types:**
- Keywords: func, struct, return, if, else, for, while, use, etc.
- Types: uint8-64, int8-64, float32, float64, bool, string, void
- Operators: +, -, *, /, =, ==, !=, <, >, &&, ||, !, ->
- Literals: integers, floats, strings, characters

### 2. Parser

**File:** `compiler/parser.h`, `compiler/parser.cpp`

**Responsibilities:**
- Build AST from token stream
- Implement precedence climbing for expressions
- Handle declarations, statements, expressions
- Error recovery and reporting

**Key Classes:**
```cpp
class Parser {
    std::vector<Token> tokens;
    size_t current;
    
    // Parsing methods (precedence climbing)
    std::unique_ptr<ExprNode> parseExpression();
    std::unique_ptr<ExprNode> parseAssignment();
    std::unique_ptr<ExprNode> parseLogicalOr();
    std::unique_ptr<ExprNode> parseLogicalAnd();
    // ... more precedence levels
};
```

**Grammar Supported:**
```
program        → declaration*
declaration    → funcDecl | structDecl | varDecl | useDecl
funcDecl       → "func" identifier "(" parameters? ")" "->" type block
structDecl     → "struct" identifier "{" varDecl* "}"
varDecl        → type identifier ("=" expression)? ";"
useDecl        → "use" identifier ";"
statement      → exprStmt | returnStmt | ifStmt | whileStmt | block
expression     → assignment
assignment     → identifier "=" assignment | logicalOr
logicalOr      → logicalAnd ("||" logicalAnd)*
logicalAnd     → equality ("&&" equality)*
equality       → comparison (("==" | "!=") comparison)*
comparison     → term (("<" | "<=" | ">" | ">=") term)*
term           → factor (("+" | "-") factor)*
factor         → unary (("*" | "/" | "%") unary)*
unary          → ("-" | "!") unary | call
call           → primary ("(" arguments? ")")*
primary        → literal | identifier | "(" expression ")"
```

### 3. AST (Abstract Syntax Tree)

**File:** `compiler/ast.h`, `compiler/ast.cpp`

**Node Hierarchy:**
```
ASTNode
├── ExprNode
│   ├── LiteralExpr
│   ├── IdentifierExpr
│   ├── BinaryExpr
│   ├── UnaryExpr
│   └── CallExpr
├── StmtNode
│   ├── ExprStmt
│   ├── ReturnStmt
│   ├── IfStmt
│   ├── WhileStmt
│   └── BlockStmt
└── DeclNode
    ├── VarDecl
    ├── FuncDecl
    ├── StructDecl
    └── UseDecl
```

**Usage Example:**
```cpp
// Build function declaration
auto funcDecl = std::make_unique<FuncDecl>(
    nameToken,           // function name
    returnTypeToken,     // return type
    parameters,          // parameter list
    bodyBlock            // function body
);
```

### 4. Code Generator

**File:** `compiler/codegen.h`, `compiler/codegen.cpp`

**Responsibilities:**
- Traverse AST and generate target code
- Type mapping (Inoto → C++)
- Handle scoping and symbol resolution
- Generate proper C++ syntax

**Type Mapping:**
| Inoto Type | C++ Type |
|------------|----------|
| uint8      | uint8_t  |
| uint32     | uint32_t |
| int32      | int32_t  |
| float32    | float    |
| float64    | double   |
| bool       | bool     |
| string     | std::string |
| void       | void     |

**Generation Strategy:**
1. Generate C++ headers (#include)
2. Generate struct declarations
3. Generate function declarations
4. Generate function bodies
5. Handle proper indentation and formatting

### 5. File Format

**File:** `compiler/fileformat.h`, `compiler/fileformat.cpp`

**.ki File Format:**
```
Header (32 bytes):
- Magic: 0x494E4F54 ("INOT")
- Version: 1
- Source offset/size
- Metadata offset/size
- Flags

Metadata:
- Author
- Description
- Created/Modified dates
- Dependencies
- Target platform

Source Code:
- Raw Inoto source code
```

**.ko File Format:**
```
Header (64 bytes):
- Magic: 0x4B45524E ("KERN")
- Version: 1
- Target architecture
- Section offsets/sizes
- Entry point
- Flags

Sections:
- Code section (machine code)
- Data section (initialized data)
- ROData section (read-only data)
- BSS section (uninitialized data)
- Symbol table
- Relocations
```

### 6. Runtime

**File:** `runtime/memory.h`, `runtime/memory.cpp`

**Memory Management:**
```cpp
class MemoryManager {
    // Deterministic allocation (fixed address)
    HyperPointer allocateDeterministic(size_t size, uint32_t flags);
    
    // Regular allocation
    HyperPointer allocate(size_t size, uint32_t flags);
    
    // Memory operations
    bool read(HyperPointer ptr, void* buffer, size_t size);
    bool write(HyperPointer ptr, const void* data, size_t size);
};
```

**Hyper-Pointer System:**
```cpp
class HyperPointer {
    uint64_t address;  // 64-bit address
    uint32_t size;     // Size of memory region
    uint32_t flags;    // Access permissions (READ, WRITE, EXECUTE)
    
    bool canRead() const;
    bool canWrite() const;
    bool canExecute() const;
};
```

## Build Process

### Complete Build Pipeline

```
1. Source Code (.ki)
   ↓
2. Lexer → Tokens
   ↓
3. Parser → AST
   ↓
4. Code Generator → C++ Code (.cpp)
   ↓
5. C++ Compiler → Object File (.o)
   ↓
6. Linker → Executable (.exe)
   ↓
7. Runtime Library → Final Executable
```

### Build Commands

```bash
# Step 1: Compile Inoto source
inotoc source.ki -o output.cpp

# Step 2: Compile C++ output
g++ -std=c++17 -c output.cpp -o output.o

# Step 3: Link with runtime
g++ output.o -L/path/to/runtime -linoto_runtime -o final.exe

# Step 4: Run
./final.exe
```

## Testing Strategy

### Unit Tests

**Lexer Tests:**
- Token recognition
- Keyword handling
- Operator precedence
- Comment skipping
- Error handling

**Parser Tests:**
- Function parsing
- Expression parsing
- Control flow parsing
- Error recovery

**Code Generator Tests:**
- Code generation correctness
- Type mapping
- Formatting

### Integration Tests

**End-to-End Tests:**
- Compile complete programs
- Verify output correctness
- Test runtime integration

### Performance Tests

**Benchmarks:**
- Compilation speed
- Memory usage
- Code size optimization

## Future Development

### Phase 2: Self-Hosting

**Goal:** Compiler viết bằng Inoto có thể biên dịch chính nó

**Steps:**
1. Write compiler in Inoto
2. Use bootstrap compiler to compile it
3. Use compiled compiler to compile itself
4. Verify output matches

### Phase 3: Native Code Generation

**Goal:** Generate machine code directly (không qua C++)

**Approaches:**
- LLVM backend integration
- Direct x86_64/ARM64 code generation
- Optimizations passes

### Phase 4: Advanced Features

**GPU Integration:**
- CUDA/OpenCL code generation
- GPU memory management
- Kernel compilation

**Security Features:**
- CYSAL framework integration
- Memory protection
- Anti-debugging

## Debugging

### Compiler Debugging

**Enable Debug Mode:**
```bash
inotoc source.ki output.cpp --debug
```

**Debug Output:**
- Token stream
- AST structure
- Generation steps

### Runtime Debugging

**Memory Statistics:**
```cpp
g_memory_manager->printStatistics();
```

**Error Handling:**
```cpp
try {
    // Runtime operations
} catch (const RuntimeError& e) {
    std::cerr << "Runtime error: " << e.what() << std::endl;
}
```

## Performance Optimization

### Compiler Optimizations

**Current:**
- Basic AST optimization
- Constant folding
- Dead code elimination

**Future:**
- Register allocation
- Loop unrolling
- Function inlining
- Vectorization

### Runtime Optimizations

**Memory:**
- Pool allocation
- Cache-friendly data structures
- SIMD operations

**I/O:**
- Buffered I/O
- Asynchronous operations

## Contributing

### Code Style

**C++ Guidelines:**
- Use C++17 features
- Follow Google C++ Style Guide
- Use RAII for resource management
- Prefer const correctness

**Naming Conventions:**
- Classes: PascalCase (Lexer, Parser)
- Functions: camelCase (parseExpression)
- Variables: snake_case (token_count)
- Constants: UPPER_SNAKE_CASE (MAX_MEMORY)

### Pull Request Process

1. Fork repository
2. Create feature branch
3. Write tests for new features
4. Ensure all tests pass
5. Update documentation
6. Submit pull request

---

**Generated with [Devin](https://devin.ai)**