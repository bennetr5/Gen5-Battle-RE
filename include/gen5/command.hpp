#pragma once

#include "gen5/pokemon.hpp"

#include <ostream>
#include <string>

namespace gen5 {

// Builds a Pokemon from the arguments of /create:
//   <pokemon> <level> <move1> [move2] [move3] [move4]
// Names containing spaces can be quoted. Throws std::invalid_argument.
Pokemon createPokemon(const std::string& args);


void printHelp(std::ostream& out);

// Runs one line of input, writing results and errors to `out`.
// False once the user quits.
bool runCommand(const std::string& line, std::ostream& out);

} // namespace gen5
