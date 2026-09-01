#ifndef INOTO_RUNTIME_H
#define INOTO_RUNTIME_H

#include "memory.h"
#include <string>
#include <vector>

namespace inoto {
namespace runtime {

// I/O operations (basic implementation)
class IO {
public:
    static void print(const std::string& message);
    static void print(int32_t value);
    static void print(uint32_t value);
    static void print(float value);
    static void print(bool value);
    
    static std::string readLine();
    static int32_t readInt();
};

// Math operations
class Math {
public:
    static float sin(float x);
    static float cos(float x);
    static float tan(float x);
    static float sqrt(float x);
    static float abs(float x);
    static float pow(float base, float exp);
    static int32_t abs(int32_t x);
};

// String operations
class String {
public:
    static uint32_t length(const std::string& str);
    static std::string substring(const std::string& str, uint32_t start, uint32_t length);
    static std::string concat(const std::string& a, const std::string& b);
    static int32_t compare(const std::string& a, const std::string& b);
};

// System operations
class System {
public:
    static uint64_t getTime();
    static void sleep(uint32_t milliseconds);
    static uint32_t getCPUCount();
    static std::string getOSName();
};

// Error handling
class RuntimeError : public std::runtime_error {
public:
    RuntimeError(const std::string& message) : std::runtime_error(message) {}
};

// Panic function (terminates program)
void panic(const std::string& message);

// Assert function (debugging)
void assert(bool condition, const std::string& message);

} // namespace runtime
} // namespace inoto

#endif // INOTO_RUNTIME_H