#ifndef INOTO_FILE_LOADER_H
#define INOTO_FILE_LOADER_H

#include "hyper_pointer.h"
#include <string>
#include <vector>
#include <cstdint>

namespace inoto {
namespace runtime {

// Magic numbers for file identification
namespace MagicNumbers {
    constexpr uint32_t KI_MAGIC = 0x494E4F54; // "INOT"
    constexpr uint32_t KO_MAGIC = 0x4B45524E; // "KERN"
}

// .ki file header (source file format)
struct KIFileHeader {
    uint32_t magic;           // Magic number: 0x494E4F54
    uint32_t version;         // File format version
    uint32_t source_offset;   // Offset to source code
    uint32_t source_size;     // Size of source code
    uint32_t metadata_offset; // Offset to metadata
    uint32_t metadata_size;   // Size of metadata
    uint32_t flags;           // File flags
    uint32_t reserved[2];     // Reserved for future use
};

// .ko file header (binary kernel object)
struct KOFileHeader {
    uint32_t magic;           // Magic number: 0x4B45524E
    uint32_t version;         // File format version
    uint32_t target_arch;     // Target architecture (x86_64, ARM64, etc.)
    uint32_t code_offset;     // Offset to machine code
    uint32_t code_size;       // Size of machine code
    uint32_t data_offset;     // Offset to data section
    uint32_t data_size;       // Size of data section
    uint32_t rodata_offset;   // Offset to read-only data
    uint32_t rodata_size;     // Size of read-only data
    uint32_t bss_offset;      // Offset to BSS section
    uint32_t bss_size;        // Size of BSS section
    uint32_t entry_point;     // Entry point address
    uint32_t flags;           // File flags
    uint32_t reserved[4];     // Reserved for future use
};

// File loader class
class FileLoader {
public:
    // Load .ki file (Inoto source)
    static bool loadKIFile(const std::string& filename, std::string& source_code);
    
    // Load .ko file (Kernel object)
    static bool loadKOFile(const std::string& filename, std::vector<uint8_t>& code_section);
    
    // Validate file headers
    static bool validateKIHeader(const KIFileHeader& header);
    static bool validateKOHeader(const KOFileHeader& header);
    
    // Execute .ko file
    static bool executeKOFile(const std::string& filename);
    
private:
    // Helper functions
    static bool readFile(const std::string& filename, std::vector<uint8_t>& buffer);
    static bool writeFile(const std::string& filename, const std::vector<uint8_t>& buffer);
};

// Runtime execution engine
class ExecutionEngine {
public:
    ExecutionEngine();
    ~ExecutionEngine();
    
    // Load and prepare .ko file for execution
    bool loadModule(const std::string& filename);
    
    // Execute loaded module
    bool execute();
    
    // Get entry point
    uint64_t getEntryPoint() const { return entry_point; }
    
private:
    std::vector<uint8_t> code_section;
    std::vector<uint8_t> data_section;
    std::vector<uint8_t> rodata_section;
    uint64_t entry_point;
    bool is_loaded;
};

} // namespace runtime
} // namespace inoto

#endif // INOTO_FILE_LOADER_H