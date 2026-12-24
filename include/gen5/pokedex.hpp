#pragma once

#include "gen5/pokemon.hpp"

#include <string_view>
#include <vector>

namespace gen5 {

// All 649 species (default forms) in National Dex order.
const std::vector<Species>& pokedex();


// Matches like findMoveByName; the Nidorans are "nidoran-f" and "nidoran-m".
const Species* findSpeciesByName(std::string_view name);

} // namespace gen5
