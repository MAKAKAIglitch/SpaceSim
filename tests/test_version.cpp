#include "spacesim/core/version.hpp"

#include <cstdlib>
#include <iostream>

int main() {
    constexpr auto current = spacesim::core::version();

    if (current.major != 0 || current.minor != 0 || current.patch != 1) {
        std::cerr << "Unexpected SpaceSim version components.\n";
        return EXIT_FAILURE;
    }

    if (spacesim::core::version_string() != "0.0.1") {
        std::cerr << "Unexpected SpaceSim version string.\n";
        return EXIT_FAILURE;
    }

    std::cout << "Version smoke test passed.\n";
    return EXIT_SUCCESS;
}
