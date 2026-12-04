#include "spacesim/core/version.hpp"

#include <iostream>

int main() {
    std::cout << "SpaceSim " << spacesim::core::version_string() << '\n';
    std::cout << "Development build — engine foundation initialized.\n";
    return 0;
}
