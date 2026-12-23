#include "gen5/movedex.hpp"
#include "gen5/pokedex.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <random>
#include <vector>

using namespace gen5;

int main() {
    std::mt19937 rng(std::random_device{}());

    std::vector<Pokemon> roster;
    roster.reserve(pokedex().size());
    for (const Species& species : pokedex()) {
        PokemonSet set;
        set.ability = species.abilities[0];
        std::vector<MoveId> ids;
        std::sample(learnset(species.id).begin(), learnset(species.id).end(),
                    std::back_inserter(ids), Pokemon::kMaxMoves, rng);
        for (MoveId id : ids) set.moves.emplace_back(movedex()[id - 1]);
        roster.emplace_back(species, set);
    }

    for (const Pokemon& p : roster) {
        std::cout << '#' << std::setfill('0') << std::setw(3) << p.speciesId()
                  << ' ' << p.name() << " Lv. " << p.level()
                  << " [" << toString(p.type1());
        if (p.type2() != Type::None) std::cout << '/' << toString(p.type2());
        std::cout << "] HP " << p.stat(Stat::HP)
                  << " Atk " << p.stat(Stat::Attack)
                  << " Def " << p.stat(Stat::Defense)
                  << " SpA " << p.stat(Stat::SpAttack)
                  << " SpD " << p.stat(Stat::SpDefense)
                  << " Spe " << p.stat(Stat::Speed) 
                  << " Moveset ";
        for (std::size_t i = 0; i < p.moveCount(); ++i) {
            std::cout << (i ? ", " : "") << p.move(i).name();
        }
        std::cout << '\n';
    }
}
