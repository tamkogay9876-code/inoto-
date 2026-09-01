#include "fileformat.h"
#include <cstring>
#include <iostream>

namespace inoto {

// Utility functions
bool writeString(std::ofstream& file, const std::string& str) {
    uint32_t size = static_cast<uint32_t>(str.size());
    file.write(reinterpret_cast<const char*>(&size), sizeof(size));
    if (size > 0) {
        file.write(str.c_str(), size);
    }
    return file.good();
}

std::string readString(std::ifstream& file, uint32_t size) {
    if (size == 0) return "";
    
    std::vector<char> buffer(size);
    file.read(buffer.data(), size);
    return std::string(buffer.data(), size);
}

// KIFile implementation
KIFile::KIFile() {
    std::memset(&header, 0, sizeof(header));
    header.magic = MagicNumbers::KI_MAGIC;
    header.version = 1;
}

bool KIFile::load(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return false;
    }
    
    // Read header
    file.read(reinterpret_cast<char*>(&header), sizeof(header));
    if (!isValid()) {
        std::cerr << "Invalid .ki file magic number" << std::endl;
        return false;
    }
    
    // Read source code
    file.seekg(header.source_offset);
    source_code.resize(header.source_size);
    file.read(&source_code[0], header.source_size);
    
    // Read metadata
    if (header.metadata_size > 0) {
        file.seekg(header.metadata_offset);
        
        uint32_t size;
        file.read(reinterpret_cast<char*>(&size), sizeof(size));
        metadata.author = readString(file, size);
        
        file.read(reinterpret_cast<char*>(&size), sizeof(size));
        metadata.description = readString(file, size);
        
        file.read(reinterpret_cast<char*>(&size), sizeof(size));
        metadata.created_date = readString(file, size);
        
        file.read(reinterpret_cast<char*>(&size), sizeof(size));
        metadata.modified_date = readString(file, size);
        
        uint32_t dep_count;
        file.read(reinterpret_cast<char*>(&dep_count), sizeof(dep_count));
        for (uint32_t i = 0; i < dep_count; i++) {
            file.read(reinterpret_cast<char*>(&size), sizeof(size));
            metadata.dependencies.push_back(readString(file, size));
        }
        
        file.read(reinterpret_cast<char*>(&size), sizeof(size));
        metadata.target_platform = readString(file, size);
    }
    
    return file.good();
}

bool KIFile::save(const std::string& filename) {
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Failed to create file: " << filename << std::endl;
        return false;
    }
    
    // Calculate offsets
    uint32_t source_offset = sizeof(header);
    uint32_t metadata_offset = source_offset + source_code.size();
    
    // Update header
    header.source_offset = source_offset;
    header.source_size = static_cast<uint32_t>(source_code.size());
    header.metadata_offset = metadata_offset;
    
    // Write header
    file.write(reinterpret_cast<const char*>(&header), sizeof(header));
    
    // Write source code
    file.write(source_code.c_str(), source_code.size());
    
    // Write metadata
    std::stringstream metadata_stream;
    writeString(metadata_stream, metadata.author);
    writeString(metadata_stream, metadata.description);
    writeString(metadata_stream, metadata.created_date);
    writeString(metadata_stream, metadata.modified_date);
    
    uint32_t dep_count = static_cast<uint32_t>(metadata.dependencies.size());
    metadata_stream.write(reinterpret_cast<const char*>(&dep_count), sizeof(dep_count));
    for (const auto& dep : metadata.dependencies) {
        writeString(metadata_stream, dep);
    }
    
    writeString(metadata_stream, metadata.target_platform);
    
    std::string metadata_str = metadata_stream.str();
    header.metadata_size = static_cast<uint32_t>(metadata_str.size());
    
    // Update header with metadata size and rewrite
    file.seekp(0);
    file.write(reinterpret_cast<const char*>(&header), sizeof(header));
    
    // Write metadata
    file.seekp(metadata_offset);
    file.write(metadata_str.c_str(), metadata_str.size());
    
    return file.good();
}

// KOFile implementation
KOFile::KOFile() {
    std::memset(&header, 0, sizeof(header));
    header.magic = MagicNumbers::KO_MAGIC;
    header.version = 1;
    header.target_arch = 1; // x86_64 default
}

bool KOFile::load(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return false;
    }
    
    // Read header
    file.read(reinterpret_cast<char*>(&header), sizeof(header));
    if (!isValid()) {
        std::cerr << "Invalid .ko file magic number" << std::endl;
        return false;
    }
    
    // Read code section
    if (header.code_size > 0) {
        file.seekg(header.code_offset);
        code_section.resize(header.code_size);
        file.read(reinterpret_cast<char*>(code_section.data()), header.code_size);
    }
    
    // Read data section
    if (header.data_size > 0) {
        file.seekg(header.data_offset);
        data_section.resize(header.data_size);
        file.read(reinterpret_cast<char*>(data_section.data()), header.data_size);
    }
    
    // Read rodata section
    if (header.rodata_size > 0) {
        file.seekg(header.rodata_offset);
        rodata_section.resize(header.rodata_size);
        file.read(reinterpret_cast<char*>(rodata_section.data()), header.rodata_size);
    }
    
    // Read symbols
    if (header.symbols_size > 0) {
        file.seekg(header.symbols_offset);
        uint32_t symbol_count = header.symbols_size / (sizeof(uint32_t) * 2 + sizeof(uint8_t) * 2 + sizeof(uint16_t));
        
        for (uint32_t i = 0; i < symbol_count; i++) {
            KOSymbol symbol;
            
            uint32_t name_size;
            file.read(reinterpret_cast<char*>(&name_size), sizeof(name_size));
            symbol.name = readString(file, name_size);
            
            file.read(reinterpret_cast<char*>(&symbol.address), sizeof(symbol.address));
            file.read(reinterpret_cast<char*>(&symbol.size), sizeof(symbol.size));
            file.read(reinterpret_cast<char*>(&symbol.type), sizeof(symbol.type));
            file.read(reinterpret_cast<char*>(&symbol.binding), sizeof(symbol.binding));
            file.read(reinterpret_cast<char*>(&symbol.section), sizeof(symbol.section));
            
            symbols.push_back(symbol);
        }
    }
    
    // Read relocations
    if (header.relocations_size > 0) {
        file.seekg(header.relocations_offset);
        uint32_t reloc_count = header.relocations_size / sizeof(KORelocation);
        
        for (uint32_t i = 0; i < reloc_count; i++) {
            KORelocation reloc;
            file.read(reinterpret_cast<char*>(&reloc), sizeof(reloc));
            relocations.push_back(reloc);
        }
    }
    
    return file.good();
}

bool KOFile::save(const std::string& filename) {
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Failed to create file: " << filename << std::endl;
        return false;
    }
    
    // Calculate offsets
    uint32_t current_offset = sizeof(header);
    
    header.code_offset = current_offset;
    header.code_size = static_cast<uint32_t>(code_section.size());
    current_offset += header.code_size;
    
    header.data_offset = current_offset;
    header.data_size = static_cast<uint32_t>(data_section.size());
    current_offset += header.data_size;
    
    header.rodata_offset = current_offset;
    header.rodata_size = static_cast<uint32_t>(rodata_section.size());
    current_offset += header.rodata_size;
    
    header.bss_offset = current_offset; // BSS is virtual, no actual data
    current_offset += header.bss_size;
    
    header.symbols_offset = current_offset;
    
    // Calculate symbols size
    std::stringstream symbols_stream;
    for (const auto& symbol : symbols) {
        uint32_t name_size = static_cast<uint32_t>(symbol.name.size());
        symbols_stream.write(reinterpret_cast<const char*>(&name_size), sizeof(name_size));
        symbols_stream.write(symbol.name.c_str(), name_size);
        symbols_stream.write(reinterpret_cast<const char*>(&symbol.address), sizeof(symbol.address));
        symbols_stream.write(reinterpret_cast<const char*>(&symbol.size), sizeof(symbol.size));
        symbols_stream.write(reinterpret_cast<const char*>(&symbol.type), sizeof(symbol.type));
        symbols_stream.write(reinterpret_cast<const char*>(&symbol.binding), sizeof(symbol.binding));
        symbols_stream.write(reinterpret_cast<const char*>(&symbol.section), sizeof(symbol.section));
    }
    
    std::string symbols_data = symbols_stream.str();
    header.symbols_size = static_cast<uint32_t>(symbols_data.size());
    current_offset += header.symbols_size;
    
    header.relocations_offset = current_offset;
    header.relocations_size = static_cast<uint32_t>(relocations.size() * sizeof(KORelocation));
    current_offset += header.relocations_size;
    
    // Write header
    file.write(reinterpret_cast<const char*>(&header), sizeof(header));
    
    // Write sections
    if (!code_section.empty()) {
        file.seekp(header.code_offset);
        file.write(reinterpret_cast<const char*>(code_section.data()), code_section.size());
    }
    
    if (!data_section.empty()) {
        file.seekp(header.data_offset);
        file.write(reinterpret_cast<const char*>(data_section.data()), data_section.size());
    }
    
    if (!rodata_section.empty()) {
        file.seekp(header.rodata_offset);
        file.write(reinterpret_cast<const char*>(rodata_section.data()), rodata_section.size());
    }
    
    // Write symbols
    if (!symbols_data.empty()) {
        file.seekp(header.symbols_offset);
        file.write(symbols_data.c_str(), symbols_data.size());
    }
    
    // Write relocations
    if (!relocations.empty()) {
        file.seekp(header.relocations_offset);
        file.write(reinterpret_cast<const char*>(relocations.data()), 
                   relocations.size() * sizeof(KORelocation));
    }
    
    return file.good();
}

} // namespace inoto