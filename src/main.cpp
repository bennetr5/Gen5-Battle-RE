#include "gen5/command.hpp"

#include <iostream>
#include <string>

int main() {
    gen5::printHelp(std::cout);
    for (std::string line; std::cout << "> " && std::getline(std::cin, line);) {
        if (!gen5::runCommand(line, std::cout)) break;
    }
}
