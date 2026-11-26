#include <iostream>
#include <quantrisk/Version.hpp>

int main() {
    std::cout << "QuantRisk " << quantrisk::version() << '\n';
    return 0;
}
