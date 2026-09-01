#include "../hyper_pointer.h"
#include <iostream>
#include <cassert>
#include <cstring>

using namespace inoto::runtime;

void test_deterministic_allocation() {
    std::cout << "Testing deterministic allocation..." << std::endl;
    
    initializeRuntime(1024 * 1024); // 1MB for testing
    
    HyperPointer ptr = allocateDeterministic(1024);
    assert(ptr.isValid());
    assert(ptr.size == 1024);
    assert(ptr.canRead());
    assert(ptr.canWrite());
    
    std::cout << "✓ Deterministic allocation test passed" << std::endl;
    
    freeMemory(ptr);
    shutdownRuntime();
}

void test_regular_allocation() {
    std::cout << "Testing regular allocation..." << std::endl;
    
    initializeRuntime(1024 * 1024);
    
    HyperPointer ptr = allocate(512);
    assert(ptr.isValid());
    assert(ptr.size == 512);
    
    std::cout << "✓ Regular allocation test passed" << std::endl;
    
    freeMemory(ptr);
    shutdownRuntime();
}

void test_memory_operations() {
    std::cout << "Testing memory operations..." << std::endl;
    
    initializeRuntime(1024 * 1024);
    
    HyperPointer ptr = allocateDeterministic(256);
    
    // Test write
    std::string test_data = "Hello, Inoto!";
    assert(g_memory_manager->write(ptr, test_data.c_str(), test_data.length()));
    
    // Test read
    char buffer[256];
    assert(g_memory_manager->read(ptr, buffer, test_data.length()));
    buffer[test_data.length()] = '\0';
    
    assert(std::string(buffer) == test_data);
    
    std::cout << "✓ Memory operations test passed" << std::endl;
    
    freeMemory(ptr);
    shutdownRuntime();
}

void test_pointer_arithmetic() {
    std::cout << "Testing pointer arithmetic..." << std::endl;
    
    HyperPointer ptr(0x1000, 1024, HyperPointer::READ | HyperPointer::WRITE);
    
    HyperPointer ptr_plus = ptr + 100;
    assert(ptr_plus.address == 0x1000 + 100);
    assert(ptr_plus.size == 1024 - 100);
    
    HyperPointer ptr_minus = ptr - 50;
    assert(ptr_minus.address == 0x1000 - 50);
    assert(ptr_minus.size == 1024 + 50);
    
    std::cout << "✓ Pointer arithmetic test passed" << std::endl;
}

void test_permissions() {
    std::cout << "Testing permission system..." << std::endl;
    
    HyperPointer read_only(0x1000, 1024, HyperPointer::READ);
    assert(read_only.canRead());
    assert(!read_only.canWrite());
    assert(!read_only.canExecute());
    
    HyperPointer write_only(0x2000, 1024, HyperPointer::WRITE);
    assert(!write_only.canRead());
    assert(write_only.canWrite());
    assert(!write_only.canExecute());
    
    HyperPointer exec_only(0x3000, 1024, HyperPointer::EXECUTE);
    assert(!exec_only.canRead());
    assert(!exec_only.canWrite());
    assert(exec_only.canExecute());
    
    HyperPointer rw(0x4000, 1024, HyperPointer::READ | HyperPointer::WRITE);
    assert(rw.canRead());
    assert(rw.canWrite());
    assert(!rw.canExecute());
    
    std::cout << "✓ Permission system test passed" << std::endl;
}

void test_bounds_checking() {
    std::cout << "Testing bounds checking..." << std::endl;
    
    initializeRuntime(1024 * 1024);
    
    HyperPointer ptr = allocateDeterministic(256);
    
    // Valid read within bounds
    char buffer[256];
    assert(g_memory_manager->read(ptr, buffer, 256));
    
    // Invalid read beyond bounds
    assert(!g_memory_manager->read(ptr, buffer, 512));
    
    std::cout << "✓ Bounds checking test passed" << std::endl;
    
    freeMemory(ptr);
    shutdownRuntime();
}

int main() {
    std::cout << "Running C++ Runtime Tests..." << std::endl;
    std::cout << "================================" << std::endl;
    
    try {
        test_deterministic_allocation();
        test_regular_allocation();
        test_memory_operations();
        test_pointer_arithmetic();
        test_permissions();
        test_bounds_checking();
        
        std::cout << std::endl;
        std::cout << "✅ All C++ runtime tests passed!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "❌ Test failed: " << e.what() << std::endl;
        return 1;
    }
}