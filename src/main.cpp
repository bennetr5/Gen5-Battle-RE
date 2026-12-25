#include "gen5/command.hpp"

#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>

#include <readline/history.h>
#include <readline/readline.h>

int main() {
    std::cout << "\n\033[31m          |========================================|\n"
              << "\033[31m     |==================================================|\n"
              << "\033[31m|============================================================|\n"
              << "\033[30m|----------------\033[0mWelcome to the PokeTerminal!\033[30m----------------|\n"
              << "\033[97m|============================================================|\033[0m\n"
              << "\033[97m     |==================================================|\033[0m\n"
              << "\033[97m          |========================================|\033[0m\n\n";

    std::cout << "Try /help to list all commands!\n\n";
    gen5::PokemonBox box;
    while (true) {
        std::cout.flush();
        const std::unique_ptr<char, decltype(&std::free)> input(readline("> "), &std::free);
        if (!input) break;
        const std::string line = input.get();
        if (!line.empty()) add_history(input.get());
        if (!gen5::runCommand(line, box, std::cout)) break;
    }
}
