#include <iostream>

#include "testing.hpp"

// Each milestone adds its test functions here.

void test_toolchain_smoke() {
    // Hand-computed reference for the first circuit (9 V, 1 kOhm, 2 kOhm divider).
    const double current = 9.0 / (1000.0 + 2000.0);
    testing::expect_near(current, 3.0e-3, 1e-12, "divider current is 3 mA");
    testing::expect_near(current * 2000.0, 6.0, 1e-12, "node 2 voltage is 6 V");
}

int main() {
    test_toolchain_smoke();

    if (testing::failures() == 0) {
        std::cout << "All tests passed.\n";
        return 0;
    }
    std::cout << testing::failures() << " test(s) failed.\n";
    return 1;
}
