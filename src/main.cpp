#include "gen5/pokedex.hpp"

#include <iomanip>
#include <iostream>
#include <vector>

using namespace gen5;

int main() {
    const Move pound({1, "Pound", Type::Normal, MoveCategory::Physical,
                      40, 100, 35, 0, true});
    
    std::vector<Pokemon> roster;
    roster.reserve(pokedex().size());
    for (const Species& species : pokedex()) {
        PokemonSet set;
        set.ability = species.abilities[0];
        set.moves = {pound};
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
                  << " Spe " << p.stat(Stat::Speed) << '\n';
    }
}
