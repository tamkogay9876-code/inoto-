#include "memory.h"
#include <iostream>
#include <stdexcept>
#include <cstring>

namespace inoto {
namespace runtime {

// Global memory manager
MemoryManager* g_memory_manager = nullptr;

HyperPointer MemoryManager::allocateDeterministic(size_t size, uint32_t flags) {
    std::lock_guard<std::mutex> lock(mutex);
    
    // Check memory limits
    if (total_allocated + size > max_memory) {
        throw std::runtime_error("Memory limit exceeded");
    }
    
    // For deterministic allocation, we use a simple linear allocation
    // In a real implementation, this would use fixed memory regions
    auto block = std::make_unique<uint8_t[]>(size);
    uint64_t address = reinterpret_cast<uint64_t>(block.get());
    
    // Store block and metadata
    allocated_blocks.push_back(std::move(block));
    
    MemoryBlock header;
    header.size = size;
    header.is_deterministic = true;
    header.ref_count = 1;
    header.user_data = nullptr;
    
    block_headers.push_back(header);
    
    total_allocated += size;
    
    return HyperPointer(address, size, flags);
}

HyperPointer MemoryManager::allocate(size_t size, uint32_t flags) {
    std::lock_guard<std::mutex> lock(mutex);
    
    // Check memory limits
    if (total_allocated + size > max_memory) {
        throw std::runtime_error("Memory limit exceeded");
    }
    
    // Regular allocation (non-deterministic)
    auto block = std::make_unique<uint8_t[]>(size);
    uint64_t address = reinterpret_cast<uint64_t>(block.get());
    
    // Store block and metadata
    allocated_blocks.push_back(std::move(block));
    
    MemoryBlock header;
    header.size = size;
    header.is_deterministic = false;
    header.ref_count = 1;
    header.user_data = nullptr;
    
    block_headers.push_back(header);
    
    total_allocated += size;
    
    return HyperPointer(address, size, flags);
}

void MemoryManager::free(HyperPointer ptr) {
    if (!ptr.isValid()) {
        return;
    }
    
    std::lock_guard<std::mutex> lock(mutex);
    
    // Find the block
    void* ptr_void = reinterpret_cast<void*>(ptr.getAddress());
    auto it = std::find_if(allocated_blocks.begin(), allocated_blocks.end(),
        [ptr_void](const std::unique_ptr<uint8_t[]>& block) {
            return reinterpret_cast<void*>(block.get()) == ptr_void;
        });
    
    if (it != allocated_blocks.end()) {
        size_t index = std::distance(allocated_blocks.begin(), it);
        total_allocated -= block_headers[index].size;
        
        // Remove block and header
        allocated_blocks.erase(it);
        block_headers.erase(block_headers.begin() + index);
    }
}

bool MemoryManager::read(HyperPointer ptr, void* buffer, size_t size) {
    if (!checkBounds(ptr, size)) {
        return false;
    }
    
    if (!checkPermissions(ptr, HyperPointer::READ)) {
        return false;
    }
    
    void* src = getPointer(ptr);
    if (!src) {
        return false;
    }
    
    std::memcpy(buffer, src, size);
    return true;
}

bool MemoryManager::write(HyperPointer ptr, const void* data, size_t size) {
    if (!checkBounds(ptr, size)) {
        return false;
    }
    
    if (!checkPermissions(ptr, HyperPointer::WRITE)) {
        return false;
    }
    
    void* dst = getPointer(ptr);
    if (!dst) {
        return false;
    }
    
    std::memcpy(dst, data, size);
    return true;
}

void* MemoryManager::getPointer(HyperPointer ptr) {
    if (!ptr.isValid()) {
        return nullptr;
    }
    
    return reinterpret_cast<void*>(ptr.getAddress());
}

void MemoryManager::printStatistics() {
    std::lock_guard<std::mutex> lock(mutex);
    
    std::cout << "Memory Statistics:" << std::endl;
    std::cout << "  Total allocated: " << total_allocated << " bytes" << std::endl;
    std::cout << "  Max memory: " << max_memory << " bytes" << std::endl;
    std::cout << "  Number of blocks: " << allocated_blocks.size() << std::endl;
    std::cout << "  Memory usage: " << (total_allocated * 100.0 / max_memory) << "%" << std::endl;
}

bool MemoryManager::checkBounds(HyperPointer ptr, size_t size) {
    if (!ptr.isValid()) {
        return false;
    }
    
    return (ptr.getAddress() + size) <= (ptr.getAddress() + ptr.getSize());
}

bool MemoryManager::checkPermissions(HyperPointer ptr, uint32_t required_flags) {
    return (ptr.getFlags() & required_flags) == required_flags;
}

// Runtime initialization
void initializeRuntime(size_t max_memory) {
    if (g_memory_manager) {
        return; // Already initialized
    }
    
    g_memory_manager = new MemoryManager(max_memory);
    std::cout << "Inoto Runtime initialized with " << max_memory << " bytes" << std::endl;
}

void shutdownRuntime() {
    if (g_memory_manager) {
        g_memory_manager->printStatistics();
        delete g_memory_manager;
        g_memory_manager = nullptr;
        std::cout << "Inoto Runtime shutdown" << std::endl;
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