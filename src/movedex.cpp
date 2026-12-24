#include "gen5/movedex.hpp"
#include "gen5/pokedex.hpp"

#include <algorithm>
#include <cctype>
#include <string>

namespace gen5 {
namespace {

std::string normalize(std::string_view name) {
    std::string result;
    for (std::size_t i = 0; i < name.size(); ++i) {
        const auto c = static_cast<unsigned char>(name[i]);
        if (name.substr(i).starts_with("♀")) result += 'f';
        else if (name.substr(i).starts_with("♂")) result += 'm';
        else if (c < 128 && std::isalnum(c)) result += static_cast<char>(std::tolower(c));
    }
    return result;
}

template <typename T>
const T* findByName(const std::vector<T>& entries, std::string_view name) {
    const std::string wanted = normalize(name);
    const auto found = std::find_if(entries.begin(), entries.end(), [&](const T& e) {
        return normalize(e.name) == wanted;
    });
    return found == entries.end() ? nullptr : &*found;
}

} // namespace

const MoveData* findMoveByName(std::string_view name) {
    return findByName(movedex(), name);
}

const Species* findSpeciesByName(std::string_view name) {
    return findByName(pokedex(), name);
}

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
