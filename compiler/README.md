# Inoto Compiler - Bootstrap Implementation

Implementation thực tế đầu tiên của compiler cho ngôn ngữ lập trình Inoto.

## Tổng quan

Đây là **bootstrap compiler** viết bằng C++17, có khả năng:
- Biên dịch file `.ki` (Inoto source) sang C++ code
- Phân tích cú pháp đầy đủ theo đặc tả Inoto
- Tạo AST (Abstract Syntax Tree) cho source code
- Generate C++ code tương đương
- Hỗ trợ file format `.ki` và `.ko` thực sự

## Kiến trúc

```
inotoc (Inoto Compiler)
├── Lexer/Tokenizer   → Phân tích source thành tokens
├── Parser            → Xây dựng AST từ tokens  
├── AST               → Cấu trúc cây biểu diễn chương trình
├── Code Generator    → Generate C++ code từ AST
└── File Format       → Xử lý file .ki và .ko
```

## Cài đặt

### Yêu cầu

- C++17 compiler (GCC 7+, Clang 5+, MSVC 2017+)
- CMake 3.10+
- Git (để clone source)

### Build trên Windows

```bash
# Clone repository
git clone https://github.com/inoto-lang/inoto.git
cd inoto/compiler

# Build với CMake
mkdir build
cd build
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release

# Hoặc dùng script build.bat
build.bat
```

### Build trên Linux/macOS

```bash
# Clone repository
git clone https://github.com/inoto-lang/inoto.git
cd inoto/compiler

# Build với CMake
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

## Sử dụng

### Biên dịch file Inoto cơ bản

```bash
# Biên dịch file .ki sang C++
./inotoc test.ki test.cpp

# Với debug mode (hiển thị tokens và AST)
./inotoc test.ki test.cpp --debug
```

### Biên dịch C++ output

```bash
# Biên dịch C++ output với g++
g++ -std=c++17 test.cpp -o test

# Link với runtime library
g++ -std=c++17 test.cpp -I../runtime -L../runtime -linoto_runtime -o test
```

## Ví dụ

### File Inoto (test.ki)

```inoto
use std;

func add_numbers(uint32 a, uint32 b) -> uint32 {
    return a + b;
}

func main() -> void {
    uint32 x = 10;
    uint32 y = 20;
    uint32 result = add_numbers(x, y);
}
```

### C++ Output (test.cpp)

```cpp
#include <stdint.h>
#include <string>
#include <iostream>

#include "std.h"

uint32_t add_numbers(uint32_t a, uint32_t b) {
    return (a + b);
}

void main() {
    uint32_t x = 10;
    uint32_t y = 20;
    uint32_t result = add_numbers(x, y);
}
```

## Tính năng đã hỗ trợ

### Lexer/Tokenizer
- ✅ Keywords: func, struct, return, if, else, for, while, use, hyper_pointer, const, true, false, null
- ✅ Types: uint8-64, int8-64, float32, float64, float, double, bool, string, void
- ✅ Operators: +, -, *, /, %, =, ==, !=, <, >, <=, >=, &&, ||, !, ->
- ✅ Literals: integers, floats, strings, characters
- ✅ Comments: // single-line, /* multi-line */

### Parser
- ✅ Function declarations với parameters
- ✅ Variable declarations với initialization
- ✅ Struct declarations
- ✅ Use declarations (imports)
- ✅ Control flow: if, else, while
- ✅ Expressions: binary, unary, function calls
- ✅ Blocks và nested scopes

### Code Generator
- ✅ Generate C++ code từ AST
- ✅ Type mapping (Inoto types → C++ types)
- ✅ Function declarations
- ✅ Variable declarations
- ✅ Control flow statements
- ✅ Expression compilation

### File Format
- ✅ .ki file format với metadata
- ✅ .ko file format cho binary output
- ✅ Magic numbers và header validation
- ✅ Section management (code, data, rodata, bss)
- ✅ Symbol table và relocations

## Runtime

Runtime library cung cấp:
- **Memory Management**: Deterministic allocation, hyper-pointers
- **I/O Operations**: print, read functions
- **Math Operations**: sin, cos, sqrt, pow, etc.
- **String Operations**: length, substring, concat, compare
- **System Operations**: time, sleep, CPU detection

## Testing

```bash
# Build tests
cd tests
mkdir build
cd build
cmake ..
make

# Run tests
ctest --verbose

# Hoặc chạy từng test
./test_lexer
./test_parser
./test_codegen
```

## Hạn chế hiện tại

Đây là version bootstrap, nên có một số hạn chế:

1. **Code Generation**: Chỉ generate C++ code, chưa generate machine code trực tiếp
2. **Optimization**: Chưa có optimization passes
3. **Error Handling**: Error messages còn cơ bản
4. **Standard Library**: Chỉ có runtime cơ bản
5. **GPU Integration**: Chưa có GPU code generation
6. **CYSAL Framework**: Chưa có security libraries integration

## Roadmap

### Phase 1: Bootstrap Complete ✅
- [x] Lexer/Tokenizer
- [x] Parser
- [x] AST
- [x] Code Generator (C++)
- [x] Runtime cơ bản
- [x] File formats
- [x] Tests

### Phase 2: Self-Hosting (Sắp tới)
- [ ] Compiler viết bằng Inoto
- [ ] Self-compilation
- [ ] Improved error messages
- [ ] Better optimization

### Phase 3: Native Code Generation
- [ ] x86_64 code generator
- [ ] ARM64 code generator
- [ ] LLVM backend integration
- [ ] Native .ko file generation

### Phase 4: Advanced Features
- [ ] GPU code generation
- [ ] CYSAL framework integration
- [ ] Security features
- [ ] Network libraries

## Đóng góp

Đây là project open source. Chúng tôi chào đón đóng góp!

1. Fork repository
2. Tạo branch cho feature
3. Commit changes
4. Push to branch
5. Mở Pull Request

## License

MIT License - xem file LICENSE để biết chi tiết.

## Liên hệ

- GitHub: https://github.com/inoto-lang/inoto
- Issues: https://github.com/inoto-lang/inoto/issues
- Documentation: https://docs.inoto-lang.org

---

**Generated with [Devin](https://devin.ai)**