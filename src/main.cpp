#include "gen5/command.hpp"

#include <iostream>
#include <string>

int main() {
    std::cout << "\n\033[31m|============================================================|\n"
              << "\033[30m|----------------\033[0mWelcome to the PokeTerminal!\033[30m----------------|\n"
              << "\033[97m|============================================================|\033[0m\n\n";
    std::cout << "Try /help to list all commands!\n\n";
    for (std::string line; std::cout << "> " && std::getline(std::cin, line);) {
        if (!gen5::runCommand(line, std::cout)) break;
    }
}
