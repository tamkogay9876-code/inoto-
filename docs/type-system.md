# Hệ thống Type và Compilation Inoto

Tài liệu kỹ thuật chi tiết về hệ thống type và quy trình compilation của Inoto.

## Hệ thống Type

### Primitive Types

#### Integer Types
```inoto
// Unsigned integers
uint8  // 8-bit unsigned (0-255)
uint16 // 16-bit unsigned (0-65,535)
uint32 // 32-bit unsigned (0-4,294,967,295)
uint64 // 64-bit unsigned (0-18,446,744,073,709,551,615)

// Signed integers
int8  // 8-bit signed (-128 to 127)
int16 // 16-bit signed (-32,768 to 32,767)
int32 // 32-bit signed (-2,147,483,648 to 2,147,483,647)
int64 // 64-bit signed (-9,223,372,036,854,775,808 to 9,223,372,036,854,775,807)
```

#### Floating Point Types
```inoto
float32  // 32-bit floating point (IEEE 754)
float64  // 64-bit floating point (IEEE 754)
float    // Alias cho float32 (platform-dependent)
double   // Alias cho float64
```

#### Special Types
```inoto
bool     // Boolean (true/false)
string   // String (UTF-8 encoded)
void     // No return value
hyper_pointer // Hardware-level pointer (64-bit)
```

### Composite Types

#### Arrays
```inoto
// Fixed-size array
uint32[10] fixed_array;

// Dynamic array
uint32[] dynamic_array = allocate_array(100);

// Array initialization
uint32[] numbers = [1, 2, 3, 4, 5];
```

#### Structs
```inoto
struct Point {
    float x;
    float y;
}

struct Rectangle {
    Point top_left;
    Point bottom_right;
    uint32 width;
    uint32 height;
}
```

#### Enums
```inoto
enum Color {
    RED,
    GREEN,
    BLUE,
    ALPHA
}

enum StatusCode : uint32 {
    SUCCESS = 0,
    ERROR = 1,
    TIMEOUT = 2
}
```

#### Unions
```inoto
union Data {
    uint32 as_uint32;
    float as_float;
    uint8 as_bytes[4];
}
```

### Function Types

#### Function Pointers
```inoto
// Function pointer declaration
func(uint32, uint32) -> uint32 math_operation;

// Function pointer assignment
math_operation = add_numbers;

// Function pointer call
uint32 result = math_operation(5, 3);
```

#### Lambda Functions
```inoto
// Lambda with capture
func() -> void lambda = || {
    print("Hello from lambda");
};

// Lambda with parameters
func(uint32 x) -> uint32 square = |x| {
    return x * x;
};
```

### Memory Types

#### Hyper-pointers
```inoto
// Basic hyper-pointer
hyper_pointer ptr;

// Typed hyper-pointer
hyper_pointer<uint32> typed_ptr;

// Array hyper-pointer
hyper_pointer<uint32[100]> array_ptr;
```

#### Memory Regions
```inoto
struct MemoryRegion {
    hyper_pointer base;
    uint32 size;
    uint32 access; // READ, WRITE, EXECUTE
}

// Create memory region
MemoryRegion region = {
    base: allocate_deterministic(4096),
    size: 4096,
    access: READ_WRITE
};
```

## Type System Features

### Type Inference
```inoto
// Auto type inference
auto number = 42;           // Inferred as int32
auto decimal = 3.14f;      // Inferred as float32
auto text = "Hello";        // Inferred as string
auto ptr = allocate(100);  // Inferred as hyper_pointer
```

### Type Casting
```inoto
// Explicit casting
uint32 value = (uint32)float_value;

// Safe casting (with bounds checking)
uint32 safe = safe_cast<uint32>(int64_value);

// Bit casting
uint32 bits = bit_cast<uint32>(float_value);
```

### Generic Types
```inoto
// Generic function
func max<T>(T a, T b) -> T {
    return a > b ? a : b;
}

// Generic struct
struct Container<T> {
    T data;
    uint32 size;
}

// Usage
Container<uint32> int_container;
Container<float> float_container;
```

### Const and Volatile
```inoto
// Const qualifier
const uint32 MAX_SIZE = 100;

// Const pointer
const hyper_pointer READ_ONLY_PTR;

// Volatile for hardware access
volatile hyper_pointer HARDWARE_REGISTER;
```

## Compilation Process

### 1. Lexical Analysis

**Input:** Source code (.ki, .ui, .gui, etc.)

**Process:**
- Tokenization
- Comment removal
- Whitespace normalization

**Output:** Token stream

### 2. Syntax Analysis

**Input:** Token stream

**Process:**
- Parse tree construction
- Syntax validation
- Error reporting

**Output:** Abstract Syntax Tree (AST)

### 3. Semantic Analysis

**Input:** AST

**Process:**
- Type checking
- Scope resolution
- Symbol table construction
- Constant folding

**Output:** Annotated AST

### 4. Intermediate Representation

**Input:** Annotated AST

**Process:**
- IR generation
- Optimization passes
- Control flow analysis

**Output:** Intermediate code

### 5. Code Generation

**Input:** Intermediate code

**Process:**
- Target code generation
- Register allocation
- Instruction scheduling

**Output:** Machine code (.ko) or Bytecode

### 6. Linking

**Input:** Object files (.ko), libraries

**Process:**
- Symbol resolution
- Relocation
- Library linking

**Output:** Executable (.exe, .tific)

## Optimization Passes

### Constant Propagation
```inoto
// Before
const uint32 SIZE = 100;
uint32 total = SIZE * 4;

// After optimization
uint32 total = 400;
```

### Dead Code Elimination
```inoto
// Before
uint32 x = 5;
uint32 y = 10;
uint32 z = x + y;
return z;

// After optimization
return 15;
```

### Loop Unrolling
```inoto
// Before
for (uint32 i = 0; i < 4; i++) {
    process(i);
}

// After optimization
process(0);
process(1);
process(2);
process(3);
```

### Inline Expansion
```inoto
// Before
func add(uint32 a, uint32 b) -> uint32 {
    return a + b;
}

uint32 result = add(5, 3);

// After optimization
uint32 result = 5 + 3;
```

### Memory Access Optimization
```inoto
// Before
for (uint32 i = 0; i < 1000; i++) {
    data[i] = data[i] * 2;
}

// After optimization (vectorized)
vector_multiply(data, data, 2.0f, 1000);
```

## Target Architectures

### x86_64
- **Calling Convention:** System V AMD64 ABI
- **Register Usage:** RAX, RBX, RCX, RDX, RSI, RDI, R8-R15
- **Stack Alignment:** 16-byte aligned
- **Instruction Set:** SSE2, AVX, AVX2 (optional)

### ARM64
- **Calling Convention:** AAPCS64
- **Register Usage:** X0-X30 (general), V0-V31 (floating)
- **Stack Alignment:** 16-byte aligned
- **Instruction Set:** NEON, SVE (optional)

### GPU Targets
- **NVIDIA:** PTX, CUDA
- **AMD:** AMDGPU ISA
- **Intel:** SPIR-V

## Build System

### Build Configuration

```inoto
struct BuildConfig {
    string target_arch;        // x86_64, ARM64
    string optimization_level; // O0, O1, O2, O3
    bool debug_symbols;        // true/false
    bool strip_binary;         // true/false
    string[] link_libraries;    // Libraries to link
    string[] compiler_flags;    // Additional flags
}
```

### Build Process

```bash
# Parse build configuration
inoto build --config build_config.ki

# Compile source files
inotoc src/core/main.ki -o build/core/main.ko

# Link object files
inotold build/core/main.ko build/binary/kernel.ko -o build/app.exe

# Package output
inoto package build/app.exe -o dist/app.tific
```

### Dependency Management

```bash
# Resolve dependencies
inoto deps resolve

# Download dependencies
inoto deps download

# Cache dependencies
inoto deps cache
```

## Runtime Environment

### Memory Layout

```
+------------------+
| Kernel Space     | (0x00000000 - 0x7FFFFFFF)
+------------------+
| User Space       | (0x80000000 - 0xFFFFFFFF)
+------------------+
| Stack            | (Grows downward)
+------------------+
| Heap             | (Grows upward)
+------------------+
| Data Segment     |
+------------------+
| Code Segment     |
+------------------+
```

### Startup Sequence

1. **Loader Phase**
   - Load executable into memory
   - Resolve dynamic symbols
   - Initialize runtime

2. **Initialization Phase**
   - Call global constructors
   - Initialize memory manager
   - Setup thread pool

3. **Main Phase**
   - Call main() function
   - Execute application logic

4. **Cleanup Phase**
   - Call global destructors
   - Cleanup resources
   - Terminate runtime

### Error Handling

```inoto
// Panic on critical errors
panic("Critical error occurred");

// Assert for debugging
assert(condition, "Assertion failed");

// Error codes
func may_fail() -> Result<uint32> {
    if (error_condition) {
        return Error(ERR_INVALID_OPERATION);
    }
    return Success(value);
}
```

## Performance Considerations

### Memory Access Patterns
- **Cache-friendly:** Sequential access, strided access
- **Cache-unfriendly:** Random access, pointer chasing

### SIMD Vectorization
```inoto
// Auto-vectorized loop
for (uint32 i = 0; i < N; i += 4) {
    // Compiler generates SIMD instructions
    data[i] = data[i] * 2;
}
```

### GPU Offloading
```inoto
// Automatic GPU offloading
#pragma gpu kernel
func process_gpu(hyper_pointer data, uint32 size) -> void {
    for (uint32 i = 0; i < size; i++) {
        data[i] = data[i] * 2;
    }
}
```

## Debugging Support

### Debug Symbols
```inoto
// Generate debug symbols
inotoc -g source.ki -o output.ko

// Strip debug symbols
strip --strip-debug output.ko
```

### Profiling
```inoto
// Enable profiling
inotoc -pg source.ki -o output.ko

// Generate profile report
gprof output.ko gmon.out > profile.txt
```

### Sanitizers
```inoto
// Address sanitizer
inotoc -fsanitize=address source.ki -o output.ko

// Thread sanitizer
inotoc -fsanitize=thread source.ki -o output.ko

// Memory sanitizer
inotoc -fsanitize=memory source.ki -o output.ko
```

## Best Practices

### Type Safety
- Use explicit types when clarity is important
- Leverage type inference for local variables
- Avoid implicit type conversions

### Memory Management
- Always pair allocations with deallocations
- Use deterministic allocation when possible
- Prefer stack allocation over heap allocation

### Performance
- Profile before optimizing
- Consider cache effects in data structures
- Use appropriate data structures for the task

### Code Organization
- Keep functions small and focused
- Use modules to organize code
- Document complex algorithms

---

**Generated with [Devin](https://devin.ai)**