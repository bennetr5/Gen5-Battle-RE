#pragma once

#include "gen5/pokemon.hpp"

#include <map>
#include <ostream>
#include <string>

namespace gen5 {

struct PokemonBox {
    std::map<int, Pokemon> pokemon;
    int nextId = 1; // never reused, so a removed ID stays invalid
};

// Builds a Pokemon from the arguments of /create:
//   <pokemon> <level> <move1> [move2] [move3] [move4]
// Names containing spaces can be quoted. Throws std::invalid_argument.
Pokemon createPokemon(const std::string& args);


void printHelp(std::ostream& out);

// Runs one line of input, writing results and errors to `out`.
// False once the user quits.
bool runCommand(const std::string& line, PokemonBox& box, std::ostream& out);

} // namespace gen5
