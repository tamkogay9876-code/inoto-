#ifndef INOTO_FILEFORMAT_H
#define INOTO_FILEFORMAT_H

#include <cstdint>
#include <string>
#include <vector>
#include <fstream>

namespace inoto {

// Magic numbers for file identification
namespace MagicNumbers {
    constexpr uint32_t KI_MAGIC = 0x494E4F54; // "INOT" in hex
    constexpr uint32_t KO_MAGIC = 0x4B45524E; // "KERN" in hex
}

// .ki file format (source file)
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

struct KIFileMetadata {
    std::string author;
    std::string description;
    std::string created_date;
    std::string modified_date;
    std::vector<std::string> dependencies;
    std::string target_platform;
};

class KIFile {
private:
    KIFileHeader header;
    KIFileMetadata metadata;
    std::string source_code;
    
public:
    KIFile();
    
    bool load(const std::string& filename);
    bool save(const std::string& filename);
    
    void setSourceCode(const std::string& code) { source_code = code; }
    std::string getSourceCode() const { return source_code; }
    
    void setMetadata(const KIFileMetadata& meta) { metadata = meta; }
    KIFileMetadata getMetadata() const { return metadata; }
    
    bool isValid() const { return header.magic == MagicNumbers::KI_MAGIC; }
};

// .ko file format (binary kernel object)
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
    uint32_t symbols_offset;  // Offset to symbol table
    uint32_t symbols_size;    // Size of symbol table
    uint32_t relocations_offset; // Offset to relocations
    uint32_t relocations_size;   // Size of relocations
    uint32_t entry_point;     // Entry point address
    uint32_t flags;           // File flags
    uint32_t reserved[4];     // Reserved for future use
};

struct KOSymbol {
    std::string name;
    uint32_t address;
    uint32_t size;
    uint8_t type;             // FUNCTION, DATA, etc.
    uint8_t binding;          // LOCAL, GLOBAL, etc.
    uint16_t section;
};

struct KORelocation {
    uint32_t offset;          // Offset in code/data
    uint32_t symbol_index;    // Index in symbol table
    uint32_t type;            // Relocation type
    int32_t addend;           // Addend for relocation
};

class KOFile {
private:
    KOFileHeader header;
    std::vector<uint8_t> code_section;
    std::vector<uint8_t> data_section;
    std::vector<uint8_t> rodata_section;
    std::vector<uint8_t> bss_section;
    std::vector<KOSymbol> symbols;
    std::vector<KORelocation> relocations;
    
public:
    KOFile();
    
    bool load(const std::string& filename);
    bool save(const std::string& filename);
    
    void setCodeSection(const std::vector<uint8_t>& code) { code_section = code; }
    std::vector<uint8_t> getCodeSection() const { return code_section; }
    
    void setDataSection(const std::vector<uint8_t>& data) { data_section = data; }
    std::vector<uint8_t> getDataSection() const { return data_section; }
    
    void setReadOnlyData(const std::vector<uint8_t>& rodata) { rodata_section = rodata; }
    std::vector<uint8_t> getReadOnlyData() const { return rodata_section; }
    
    void setBSSSize(uint32_t size) { header.bss_size = size; }
    uint32_t getBSSSize() const { return header.bss_size; }
    
    void addSymbol(const KOSymbol& symbol) { symbols.push_back(symbol); }
    std::vector<KOSymbol> getSymbols() const { return symbols; }
    
    void addRelocation(const KORelocation& reloc) { relocations.push_back(reloc); }
    std::vector<KORelocation> getRelocations() const { return relocations; }
    
    void setEntryPoint(uint32_t addr) { header.entry_point = addr; }
    uint32_t getEntryPoint() const { return header.entry_point; }
    
    void setTargetArch(uint32_t arch) { header.target_arch = arch; }
    uint32_t getTargetArch() const { return header.target_arch; }
    
    bool isValid() const { return header.magic == MagicNumbers::KO_MAGIC; }
};

// Utility functions
bool writeString(std::ofstream& file, const std::string& str);
std::string readString(std::ifstream& file, uint32_t size);

} // namespace inoto

#endif // INOTO_FILEFORMAT_H