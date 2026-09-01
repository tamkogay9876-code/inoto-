#include "hyper_pointer.h"
#include <iostream>
#include <cstring>
#include <stdexcept>

namespace inoto {
namespace runtime {

// Global memory manager
DeterministicMemoryManager* g_memory_manager = nullptr;

DeterministicMemoryManager::DeterministicMemoryManager(size_t max_mem)
    : next_deterministic_addr(0x10000000) // Start at 256MB for deterministic mapping
    , total_allocated(0)
    , max_memory(max_mem)
{
    std::cout << "Inoto Runtime Engine initialized with " << max_memory << " bytes" << std::endl;
}

DeterministicMemoryManager::~DeterministicMemoryManager() {
    // Free all blocks
    for (auto& block : blocks) {
        if (block.actual_ptr) {
            delete[] static_cast<uint8_t*>(block.actual_ptr);
        }
    }
}

HyperPointer DeterministicMemoryManager::allocateDeterministic(size_t size, uint32_t flags) {
    std::lock_guard<std::mutex> lock(mutex);
    
    // Check memory limits
    if (total_allocated + size > max_memory) {
        throw std::runtime_error("Memory limit exceeded in deterministic allocation");
    }
    
    // Allocate actual memory
    uint8_t* actual_ptr = new uint8_t[size];
    uint64_t det_addr = next_deterministic_addr;
    next_deterministic_addr += ((size + 15) & ~15); // Align to 16 bytes
    
    // Store block info
    MemoryBlock block;
    block.base_address = det_addr;
    block.size = static_cast<uint32_t>(size);
    block.ref_count = 1;
    block.is_deterministic = true;
    block.actual_ptr = actual_ptr;
    
    blocks.push_back(block);
    total_allocated += size;
    
    std::cout << "Allocated deterministic memory: 0x" << std::hex << det_addr 
              << std::dec << " (" << size << " bytes)" << std::endl;
    
    return HyperPointer(det_addr, size, flags);
}

HyperPointer DeterministicMemoryManager::allocate(size_t size, uint32_t flags) {
    std::lock_guard<std::mutex> lock(mutex);
    
    // Check memory limits
    if (total_allocated + size > max_memory) {
        throw std::runtime_error("Memory limit exceeded");
    }
    
    // Allocate actual memory
    uint8_t* actual_ptr = new uint8_t[size];
    uint64_t addr = reinterpret_cast<uint64_t>(actual_ptr);
    
    // Store block info
    MemoryBlock block;
    block.base_address = addr;
    block.size = static_cast<uint32_t>(size);
    block.ref_count = 1;
    block.is_deterministic = false;
    block.actual_ptr = actual_ptr;
    
    blocks.push_back(block);
    total_allocated += size;
    
    return HyperPointer(addr, size, flags);
}

void DeterministicMemoryManager::free(HyperPointer ptr) {
    if (!ptr.isValid()) {
        return;
    }
    
    std::lock_guard<std::mutex> lock(mutex);
    
    MemoryBlock* block = findBlock(ptr.address);
    if (block) {
        block->ref_count--;
        if (block->ref_count == 0) {
            if (block->actual_ptr) {
                delete[] static_cast<uint8_t*>(block->actual_ptr);
                block->actual_ptr = nullptr;
            }
            total_allocated -= block->size;
            
            // Remove block from vector
            auto it = std::find_if(blocks.begin(), blocks.end(),
                [ptr](const MemoryBlock& b) { return b.base_address == ptr.address; });
            if (it != blocks.end()) {
                blocks.erase(it);
            }
        }
    }
}

bool DeterministicMemoryManager::read(HyperPointer ptr, void* buffer, size_t size) {
    if (!checkBounds(ptr, size)) {
        std::cerr << "Bounds check failed in read operation" << std::endl;
        return false;
    }
    
    if (!checkPermissions(ptr, HyperPointer::READ)) {
        std::cerr << "Permission check failed in read operation" << std::endl;
        return false;
    }
    
    void* src = getPointer(ptr);
    if (!src) {
        return false;
    }
    
    std::memcpy(buffer, src, size);
    return true;
}

bool DeterministicMemoryManager::write(HyperPointer ptr, const void* data, size_t size) {
    if (!checkBounds(ptr, size)) {
        std::cerr << "Bounds check failed in write operation" << std::endl;
        return false;
    }
    
    if (!checkPermissions(ptr, HyperPointer::WRITE)) {
        std::cerr << "Permission check failed in write operation" << std::endl;
        return false;
    }
    
    void* dst = getPointer(ptr);
    if (!dst) {
        return false;
    }
    
    std::memcpy(dst, data, size);
    return true;
}

void* DeterministicMemoryManager::getPointer(HyperPointer ptr) {
    if (!ptr.isValid()) {
        return nullptr;
    }
    
    MemoryBlock* block = findBlock(ptr.address);
    if (block && block->actual_ptr) {
        // Calculate offset from base address
        uint64_t offset = ptr.address - block->base_address;
        return static_cast<uint8_t*>(block->actual_ptr) + offset;
    }
    
    return nullptr;
}

void DeterministicMemoryManager::printStatistics() {
    std::lock_guard<std::mutex> lock(mutex);
    
    std::cout << "=== Inoto Runtime Statistics ===" << std::endl;
    std::cout << "Total allocated: " << total_allocated << " bytes" << std::endl;
    std::cout << "Max memory: " << max_memory << " bytes" << std::endl;
    std::cout << "Number of blocks: " << blocks.size() << std::endl;
    std::cout << "Memory usage: " << (total_allocated * 100.0 / max_memory) << "%" << std::endl;
    std::cout << "===============================" << std::endl;
}

bool DeterministicMemoryManager::checkBounds(HyperPointer ptr, size_t size) {
    if (!ptr.isValid()) {
        return false;
    }
    
    return (ptr.address + size) <= (ptr.address + ptr.size);
}

bool DeterministicMemoryManager::checkPermissions(HyperPointer ptr, uint32_t required_flags) {
    return (ptr.flags & required_flags) == required_flags;
}

DeterministicMemoryManager::MemoryBlock* DeterministicMemoryManager::findBlock(uint64_t address) {
    for (auto& block : blocks) {
        if (block.base_address == address) {
            return &block;
        }
    }
    return nullptr;
}

// Runtime initialization
void initializeRuntime(size_t max_memory) {
    if (g_memory_manager) {
        return; // Already initialized
    }
    
    g_memory_manager = new DeterministicMemoryManager(max_memory);
    std::cout << "Inoto Runtime Engine v1.0 initialized" << std::endl;
}

void shutdownRuntime() {
    if (g_memory_manager) {
        g_memory_manager->printStatistics();
        delete g_memory_manager;
        g_memory_manager = nullptr;
        std::cout << "Inoto Runtime Engine shutdown" << std::endl;
    }
}

// Convenience functions
HyperPointer allocateDeterministic(size_t size) {
    if (!g_memory_manager) {
        throw std::runtime_error("Runtime not initialized");
    }
    return g_memory_manager->allocateDeterministic(size);
}

HyperPointer allocate(size_t size) {
    if (!g_memory_manager) {
        throw std::runtime_error("Runtime not initialized");
    }
    return g_memory_manager->allocate(size);
}

void freeMemory(HyperPointer ptr) {
    if (!g_memory_manager) {
        throw std::runtime_error("Runtime not initialized");
    }
    g_memory_manager->free(ptr);
}

} // namespace runtime
} // namespace inoto