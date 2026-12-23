#include "gen5/movedex.hpp"
#include "gen5/pokedex.hpp"

#include <algorithm>

namespace gen5 {

bool canLearn(SpeciesId species, MoveId move) {
    const auto& moves = learnset(species);
    return std::binary_search(moves.begin(), moves.end(), move);
}

std::vector<SpeciesId> learners(MoveId move) {
    std::vector<SpeciesId> result;
    for (const Species& species : pokedex()) {
        if (canLearn(species.id, move)) result.push_back(species.id);
    }
    return result;
}

} // namespace gen5
