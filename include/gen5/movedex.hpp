#pragma once

#include "gen5/move.hpp"

#include <vector>

namespace gen5 {

// All 559 moves, ordered by id (movedex()[id - 1]).
const std::vector<MoveData>& movedex();

// Sorted ids of the moves a species can learn in BW or B2W2, including those
// of its pre-evolutions. Throws std::out_of_range for an unknown species.
const std::vector<MoveId>& learnset(SpeciesId species);

bool canLearn(SpeciesId species, MoveId move);
std::vector<SpeciesId> learners(MoveId move);

} // namespace gen5
