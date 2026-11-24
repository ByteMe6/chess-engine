#pragma once

#include <iostream>
#include <string>

extern int failedCount;

inline void check(const std::string& name, const std::string& got, const std::string& expected) {
    if (got == expected) {
        std::cout << "OK   " << name << std::endl;
    } else {
        std::cout << "FAIL " << name << "\n  got:      " << got << "\n  expected: " << expected << std::endl;
        failedCount++;
    }
}

inline void checkTrue(const std::string& name, bool condition) {
    if (condition) {
        std::cout << "OK   " << name << std::endl;
    } else {
        std::cout << "FAIL " << name << std::endl;
        failedCount++;
    }
}
