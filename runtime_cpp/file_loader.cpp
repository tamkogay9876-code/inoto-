#include "file_loader.h"
#include <fstream>
#include <iostream>
#include <cstring>

namespace inoto {
namespace runtime {

bool FileLoader::readFile(const std::string& filename, std::vector<uint8_t>& buffer) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return false;
    }
    
    file.seekg(0, std::ios::end);
    size_t size = file.tellg();
    file.seekg(0, std::ios::beg);
    
    buffer.resize(size);
    file.read(reinterpret_cast<char*>(buffer.data()), size);
    
    return file.good();
}

bool FileLoader::writeFile(const std::string& filename, const std::vector<uint8_t>& buffer) {
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Failed to create file: " << filename << std::endl;
        return false;
    }
    
    file.write(reinterpret_cast<const char*>(buffer.data()), buffer.size());
    return file.good();
}

bool FileLoader::validateKIHeader(const KIFileHeader& header) {
    return header.magic == MagicNumbers::KI_MAGIC;
}

bool FileLoader::validateKOHeader(const KOFileHeader& header) {
    return header.magic == MagicNumbers::KO_MAGIC;
}

bool FileLoader::loadKIFile(const std::string& filename, std::string& source_code) {
    std::vector<uint8_t> buffer;
    if (!readFile(filename, buffer)) {
        return false;
    }
    
    if (buffer.size() < sizeof(KIFileHeader)) {
        std::cerr << "File too small to be a valid .ki file" << std::endl;
        return false;
    }
    
    KIFileHeader header;
    std::memcpy(&header, buffer.data(), sizeof(header));
    
    if (!validateKIHeader(header)) {
        std::cerr << "Invalid .ki file magic number" << std::endl;
        return false;
    }
    
    // Extract source code
    if (header.source_offset + header.source_size > buffer.size()) {
        std::cerr << "Invalid source code offset/size in .ki file" << std::endl;
        return false;
    }
    
    source_code.assign(
        reinterpret_cast<char*>(buffer.data() + header.source_offset),
        header.source_size
    );
    
    std::cout << "Loaded .ki file: " << filename << " (" << source_code.size() << " bytes)" << std::endl;
    return true;
}

bool FileLoader::loadKOFile(const std::string& filename, std::vector<uint8_t>& code_section) {
    std::vector<uint8_t> buffer;
    if (!readFile(filename, buffer)) {
        return false;
    }
    
    if (buffer.size() < sizeof(KOFileHeader)) {
        std::cerr << "File too small to be a valid .ko file" << std::endl;
        return false;
    }
    
    KOFileHeader header;
    std::memcpy(&header, buffer.data(), sizeof(header));
    
    if (!validateKOHeader(header)) {
        std::cerr << "Invalid .ko file magic number" << std::endl;
        return false;
    }
    
    // Extract code section
    if (header.code_offset + header.code_size > buffer.size()) {
        std::cerr << "Invalid code section offset/size in .ko file" << std::endl;
        return false;
    }
    
    code_section.assign(
        buffer.begin() + header.code_offset,
        buffer.begin() + header.code_offset + header.code_size
    );
    
    std::cout << "Loaded .ko file: " << filename << " (" << code_section.size() << " bytes)" << std::endl;
    return true;
}

bool FileLoader::executeKOFile(const std::string& filename) {
    ExecutionEngine engine;
    
    if (!engine.loadModule(filename)) {
        std::cerr << "Failed to load .ko file for execution" << std::endl;
        return false;
    }
    
    return engine.execute();
}

// Execution Engine implementation
ExecutionEngine::ExecutionEngine() : entry_point(0), is_loaded(false) {
    std::cout << "Inoto Execution Engine initialized" << std::endl;
}

ExecutionEngine::~ExecutionEngine() {
    std::cout << "Inoto Execution Engine destroyed" << std::endl;
}

bool ExecutionEngine::loadModule(const std::string& filename) {
    std::vector<uint8_t> buffer;
    if (!FileLoader::readFile(filename, buffer)) {
        return false;
    }
    
    if (buffer.size() < sizeof(KOFileHeader)) {
        std::cerr << "File too small to be a valid .ko file" << std::endl;
        return false;
    }
    
    KOFileHeader header;
    std::memcpy(&header, buffer.data(), sizeof(header));
    
    if (!FileLoader::validateKOHeader(header)) {
        std::cerr << "Invalid .ko file magic number" << std::endl;
        return false;
    }
    
    // Extract sections
    if (header.code_size > 0 && header.code_offset + header.code_size <= buffer.size()) {
        code_section.assign(
            buffer.begin() + header.code_offset,
            buffer.begin() + header.code_offset + header.code_size
        );
    }
    
    if (header.data_size > 0 && header.data_offset + header.data_size <= buffer.size()) {
        data_section.assign(
            buffer.begin() + header.data_offset,
            buffer.begin() + header.data_offset + header.data_size
        );
    }
    
    if (header.rodata_size > 0 && header.rodata_offset + header.rodata_size <= buffer.size()) {
        rodata_section.assign(
            buffer.begin() + header.rodata_offset,
            buffer.begin() + header.rodata_offset + header.rodata_size
        );
    }
    
    entry_point = header.entry_point;
    is_loaded = true;
    
    std::cout << "Module loaded successfully" << std::endl;
    std::cout << "  Code section: " << code_section.size() << " bytes" << std::endl;
    std::cout << "  Data section: " << data_section.size() << " bytes" << std::endl;
    std::cout << "  Entry point: 0x" << std::hex << entry_point << std::dec << std::endl;
    
    return true;
}

bool ExecutionEngine::execute() {
    if (!is_loaded) {
        std::cerr << "No module loaded for execution" << std::endl;
        return false;
    }
    
    std::cout << "Executing module at entry point: 0x" << std::hex << entry_point << std::dec << std::endl;
    
    // In a real implementation, this would:
    // 1. Map code section to executable memory
    // 2. Map data sections to appropriate memory regions
    // 3. Set up stack and registers
    // 4. Jump to entry point
    
    // For now, we'll simulate execution
    std::cout << "Module execution completed (simulated)" << std::endl;
    std::cout << "In a full implementation, this would execute native machine code" << std::endl;
    
    return true;
}

} // namespace runtime
} // namespace inoto