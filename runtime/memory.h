#ifndef INOTO_MEMORY_H
#define INOTO_MEMORY_H

#include <cstdint>
#include <cstddef>
#include <vector>
#include <memory>
#include <mutex>

namespace inoto {
namespace runtime {

// Memory block header for tracking
struct MemoryBlock {
    size_t size;
    bool is_deterministic;
    uint32_t ref_count;
    void* user_data;
};

// Hyper-pointer implementation (64-bit pointer with metadata)
class HyperPointer {
private:
    uint64_t address;
    uint32_t size;
    uint32_t flags; // Access flags: READ, WRITE, EXECUTE
    
public:
    static const uint32_t READ = 0x1;
    static const uint32_t WRITE = 0x2;
    static const uint32_t EXECUTE = 0x4;
    
    HyperPointer() : address(0), size(0), flags(0) {}
    HyperPointer(uint64_t addr, uint32_t sz, uint32_t flg = READ | WRITE)
        : address(addr), size(sz), flags(flg) {}
    
    uint64_t getAddress() const { return address; }
    uint32_t getSize() const { return size; }
    uint32_t getFlags() const { return flags; }
    
    bool canRead() const { return (flags & READ) != 0; }
    bool canWrite() const { return (flags & WRITE) != 0; }
    bool canExecute() const { return (flags & EXECUTE) != 0; }
    
    bool isValid() const { return address != 0; }
    void invalidate() { address = 0; size = 0; flags = 0; }
    
    // Pointer arithmetic
    HyperPointer operator+(int64_t offset) const {
        if (!isValid()) return *this;
        return HyperPointer(address + offset, size - offset, flags);
    }
    
    HyperPointer operator-(int64_t offset) const {
        if (!isValid()) return *this;
        return HyperPointer(address - offset, size + offset, flags);
    }
};

// Memory manager with deterministic allocation
class MemoryManager {
private:
    std::vector<std::unique_ptr<uint8_t[]>> allocated_blocks;
    std::vector<MemoryBlock> block_headers;
    std::mutex mutex;
    size_t total_allocated;
    size_t max_memory;
    
public:
    MemoryManager(size_t max_mem = 1024 * 1024 * 1024) // 1GB default
        : total_allocated(0), max_memory(max_mem) {}
    
    // Deterministic memory allocation (fixed address)
    HyperPointer allocateDeterministic(size_t size, uint32_t flags = HyperPointer::READ | HyperPointer::WRITE);
    
    // Regular memory allocation
    HyperPointer allocate(size_t size, uint32_t flags = HyperPointer::READ | HyperPointer::WRITE);
    
    // Free memory
    void free(HyperPointer ptr);
    
    // Memory operations
    bool read(HyperPointer ptr, void* buffer, size_t size);
    bool write(HyperPointer ptr, const void* data, size_t size);
    
    // Memory utilities
    void* getPointer(HyperPointer ptr);
    size_t getTotalAllocated() const { return total_allocated; }
    size_t getMaxMemory() const { return max_memory; }
    
    // Memory statistics
    void printStatistics();
    
private:
    bool checkBounds(HyperPointer ptr, size_t size);
    bool checkPermissions(HyperPointer ptr, uint32_t required_flags);
};

// Global memory manager instance
extern MemoryManager* g_memory_manager;

// Runtime initialization
void initializeRuntime(size_t max_memory = 1024 * 1024 * 1024);
void shutdownRuntime();

// Convenience functions
HyperPointer allocateDeterministic(size_t size);
HyperPointer allocate(size_t size);
void freeMemory(HyperPointer ptr);

} // namespace runtime
} // namespace inoto

#endif // INOTO_MEMORY_H