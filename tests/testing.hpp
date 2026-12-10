// Minimal test helpers: no external framework, so every line is readable.
#pragma once

#include <cmath>
#include <iostream>
#include <string>

namespace testing {

inline int& failures() {
    static int count = 0;
    return count;
}

inline void expect_true(bool condition, const std::string& what) {
    if (!condition) {
        std::cerr << "  FAIL: " << what << '\n';
        ++failures();
    }
}

inline void expect_near(double actual, double expected, double tolerance,
                        const std::string& what) {
    if (std::fabs(actual - expected) > tolerance) {
        std::cerr << "  FAIL: " << what << " -> got " << actual
                  << ", expected " << expected << " (tol " << tolerance << ")\n";
        ++failures();
    }
}

}  // namespace testing
