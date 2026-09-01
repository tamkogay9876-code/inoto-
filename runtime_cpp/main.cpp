#include "hyper_pointer.h"
#include "file_loader.h"
#include <iostream>
#include <string>

using namespace inoto::runtime;

int main(int argc, char* argv[]) {
    std::cout << "========================================" << std::endl;
    std::cout << "   Inoto Runtime Engine v1.0 (C++23)"  << std::endl;
    std::cout << "   Zero-GC Hyper-pointer System"       << std::endl;
    std::cout << "========================================" << std::endl;
    std::endl;
    
    // Initialize runtime
    initializeRuntime(1024 * 1024 * 1024); // 1GB
    
    try {
        if (argc < 2) {
            std::cout << "Usage: inoto_runtime <file.ki|file.ko>" << std::endl;
            std::cout << std::endl;
            std::cout << "Examples:" << std::endl;
            std::cout << "  inoto_runtime program.ki    # Load and execute .ki source" << std::endl;
            std::cout << "  inoto_runtime module.ko     # Execute .ko binary" << std::endl;
            return 1;
        }
        
        std::string filename = argv[1];
        std::cout << "Loading file: " << filename << std::endl;
        
        // Check file extension
        if (filename.ends_with(".ki")) {
            // Load .ki source file
            std::string source_code;
            if (FileLoader::loadKIFile(filename, source_code)) {
                std::cout << "Source code loaded successfully:" << std::endl;
                std::cout << "--- Source Code ---" << std::endl;
                std::cout << source_code << std::endl;
                std::cout << "--- End Source Code ---" << std::endl;
                
                // In a full implementation, this would:
                // 1. Parse the source code
                // 2. Compile to .ko format
                // 3. Execute the compiled code
                
                std::cout << "Note: .ki files require a compiler to be executed" << std::endl;
                std::cout << "This runtime engine can only execute .ko (kernel object) files" << std::endl;
            }
        } else if (filename.ends_with(".ko")) {
            // Execute .ko binary file
            if (FileLoader::executeKOFile(filename)) {
                std::cout << "Execution completed successfully" << std::endl;
            } else {
                std::cerr << "Execution failed" << std::endl;
                return 1;
            }
        } else {
            std::cerr << "Unknown file type. Expected .ki or .ko extension" << std::endl;
            return 1;
        }
        
        // Test hyper-pointer system
        std::cout << std::endl;
        std::cout << "=== Testing Hyper-pointer System ===" << std::endl;
        
        // Allocate deterministic memory
        HyperPointer ptr1 = allocateDeterministic(1024);
        std::cout << "Allocated deterministic memory: 0x" << std::hex << ptr1.address << std::dec << std::endl;
        
        // Allocate regular memory
        HyperPointer ptr2 = allocate(512);
        std::cout << "Allocated regular memory: 0x" << std::hex << ptr2.address << std::dec << std::endl;
        
        // Test memory operations
        std::string test_data = "Hello from Inoto Runtime!";
        if (g_memory_manager->write(ptr1, test_data.c_str(), test_data.length())) {
            std::cout << "Write operation successful" << std::endl;
        }
        
        char read_buffer[256];
        if (g_memory_manager->read(ptr1, read_buffer, test_data.length())) {
            read_buffer[test_data.length()] = '\0';
            std::cout << "Read operation successful: " << read_buffer << std::endl;
        }
        
        // Free memory
        freeMemory(ptr1);
        freeMemory(ptr2);
        std::cout << "Memory freed successfully" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Runtime error: " << e.what() << std::endl;
        shutdownRuntime();
        return 1;
    }
    
    // Shutdown runtime
    shutdownRuntime();
    
    return 0;
}