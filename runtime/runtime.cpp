#include "runtime.h"
#include <iostream>
#include <cmath>
#include <chrono>
#include <thread>
#include <sstream>

namespace inoto {
namespace runtime {

// I/O operations
void IO::print(const std::string& message) {
    std::cout << message;
}

void IO::print(int32_t value) {
    std::cout << value;
}

void IO::print(uint32_t value) {
    std::cout << value;
}

void IO::print(float value) {
    std::cout << value;
}

void IO::print(bool value) {
    std::cout << (value ? "true" : "false");
}

std::string IO::readLine() {
    std::string line;
    std::getline(std::cin, line);
    return line;
}

int32_t IO::readInt() {
    int32_t value;
    std::cin >> value;
    return value;
}

// Math operations
float Math::sin(float x) {
    return std::sin(x);
}

float Math::cos(float x) {
    return std::cos(x);
}

float Math::tan(float x) {
    return std::tan(x);
}

float Math::sqrt(float x) {
    if (x < 0) {
        throw RuntimeError("Square root of negative number");
    }
    return std::sqrt(x);
}

float Math::abs(float x) {
    return std::fabs(x);
}

float Math::pow(float base, float exp) {
    return std::pow(base, exp);
}

int32_t Math::abs(int32_t x) {
    return std::abs(x);
}

// String operations
uint32_t String::length(const std::string& str) {
    return static_cast<uint32_t>(str.length());
}

std::string String::substring(const std::string& str, uint32_t start, uint32_t length) {
    if (start + length > str.length()) {
        throw RuntimeError("Substring out of bounds");
    }
    return str.substr(start, length);
}

std::string String::concat(const std::string& a, const std::string& b) {
    return a + b;
}

int32_t String::compare(const std::string& a, const std::string& b) {
    return a.compare(b);
}

// System operations
uint64_t System::getTime() {
    auto now = std::chrono::system_clock::now();
    auto duration = now.time_since_epoch();
    return std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
}

void System::sleep(uint32_t milliseconds) {
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

uint32_t System::getCPUCount() {
    return std::thread::hardware_concurrency();
}

std::string System::getOSName() {
#ifdef _WIN32
    return "Windows";
#elif __linux__
    return "Linux";
#elif __APPLE__
    return "macOS";
#else
    return "Unknown";
#endif
}

// Error handling
void panic(const std::string& message) {
    std::cerr << "PANIC: " << message << std::endl;
    std::cerr << "Terminating program..." << std::endl;
    std::exit(1);
}

void assert(bool condition, const std::string& message) {
#ifndef NDEBUG
    if (!condition) {
        std::cerr << "ASSERTION FAILED: " << message << std::endl;
        panic(message);
    }
#endif
}

} // namespace runtime
} // namespace inoto