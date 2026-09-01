#ifndef INOTO_HYPER_POINTER_H
#define INOTO_HYPER_POINTER_H

#include <cstdint>
#include <cstddef>
#include <memory>
#include <mutex>
#include <vector>

namespace inoto {
namespace runtime {

// Hyper-pointer with 64-bit address and metadata
struct HyperPointer {
    uint64_t address;      // 64-bit memory address
    uint32_t size;         // Size of memory region
    uint32_t flags;        // Access permissions
    
    // Permission flags
    static constexpr uint32_t READ = 0x1;
    static constexpr uint32_t WRITE = 0x2;
    static constexpr uint32_t EXECUTE = 0x4;
    
    HyperPointer() : address(0), size(0), flags(0) {}
    HyperPointer(uint64_t addr, uint32_t sz, uint32_t flg = READ | WRITE)
        : address(addr), size(sz), flags(flg) {}
    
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

// Deterministic Memory Mapping - Zero-GC core
class DeterministicMemoryManager {
private:
    struct MemoryBlock {
        uint64_t base_address;
        uint32_t size;
        uint32_t ref_count;
        bool is_deterministic;
        void* actual_ptr;
    };
    
    std::vector<MemoryBlock> blocks;
    std::mutex mutex;
    uint64_t next_deterministic_addr;
    size_t total_allocated;
    size_t max_memory;
    
public:
    DeterministicMemoryManager(size_t max_mem = 1024 * 1024 * 1024); // 1GB default
    ~DeterministicMemoryManager();
    
    // Deterministic allocation (fixed address)
    HyperPointer allocateDeterministic(size_t size, uint32_t flags = HyperPointer::READ | HyperPointer::WRITE);
    
    // Regular allocation
    HyperPointer allocate(size_t size, uint32_t flags = HyperPointer::READ | HyperPointer::WRITE);
    
    // Free memory
    void free(HyperPointer ptr);
    
    // Memory operations with bounds checking
    bool read(HyperPointer ptr, void* buffer, size_t size);
    bool write(HyperPointer ptr, const void* data, size_t size);
    
    // Get raw pointer from hyper-pointer
    void* getPointer(HyperPointer ptr);
    
    // Statistics
    size_t getTotalAllocated() const { return total_allocated; }
    size_t getMaxMemory() const { return max_memory; }
    void printStatistics();
    
private:
    bool checkBounds(HyperPointer ptr, size_t size);
    bool checkPermissions(HyperPointer ptr, uint32_t required_flags);
    MemoryBlock* findBlock(uint64_t address);
};

// Global runtime instance
extern DeterministicMemoryManager* g_memory_manager;

// Runtime initialization
void initializeRuntime(size_t max_memory = 1024 * 1024 * 1024);
void shutdownRuntime();

// Convenience functions
HyperPointer allocateDeterministic(size_t size);
HyperPointer allocate(size_t size);
void freeMemory(HyperPointer ptr);

} // namespace runtime
} // namespace inoto

#endif // INOTO_HYPER_POINTER_H