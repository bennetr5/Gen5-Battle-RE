#include "gen5/pokedex.hpp"

#include <iostream>
#include <stdexcept>

using namespace gen5;

static int failures = 0;

#define CHECK(expr)                                                        \
    do {                                                                   \
        if (!(expr)) {                                                     \
            std::cerr << __FILE__ << ':' << __LINE__ << ": " #expr "\n";   \
            ++failures;                                                    \
        }                                                                  \
    } while (false)

static const Species garchomp{445, "Garchomp", Type::Dragon, Type::Ground,
                              {108, 130, 95, 80, 85, 102}, 950};

static PokemonSet exampleSet() {
    PokemonSet set;
    set.level = 78;
    set.nature = Nature::Adamant;
    set.ivs = {24, 12, 30, 16, 23, 5};
    set.evs = {74, 190, 91, 48, 84, 23};
    set.ability = 8;
    set.moves = {
        Move({89, "Earthquake", Type::Ground, MoveCategory::Physical, 100, 100, 10}),
        Move({200, "Outrage", Type::Dragon, MoveCategory::Physical, 120, 100, 10})};
    return set;
}

static bool rejects(const PokemonSet& set) {
    try {
        Pokemon p(garchomp, set);
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

static void testStats() {
    const Pokemon p(garchomp, exampleSet());
    CHECK((p.stat(Stat::HP) == 289));
    CHECK((p.stat(Stat::Attack) == 278));
    CHECK((p.stat(Stat::Defense) == 193));
    CHECK((p.stat(Stat::SpAttack) == 135));
    CHECK((p.stat(Stat::SpDefense) == 171));
    CHECK((p.stat(Stat::Speed) == 171));
    CHECK(p.hp() == p.maxHp());
    CHECK(p.name() == "Garchomp");

    const Species shedinja{292, "Shedinja", Type::Bug, Type::Ghost,
                           {1, 90, 45, 30, 30, 40}, 12};
    CHECK(Pokemon(shedinja, exampleSet()).maxHp() == 1);
}

static void testValidation() {
    PokemonSet set = exampleSet();
    set.level = 101;
    CHECK(rejects(set));
    set = exampleSet();
    set.ivs[0] = 32;
    CHECK(rejects(set));
    set = exampleSet();
    set.evs = {255, 255, 4, 0, 0, 0};
    CHECK(rejects(set));
    set = exampleSet();
    set.moves.clear();
    CHECK(rejects(set));
}

static void testStages() {
    Pokemon p(garchomp, exampleSet());
    CHECK(p.modifyStage(BoostStat::Attack, 2) == 2);
    CHECK(p.boostedStat(Stat::Attack) == 556);
    CHECK(p.modifyStage(BoostStat::Attack, 12) == 4);
    CHECK(p.modifyStage(BoostStat::Speed, -1) == -1);
    CHECK(p.boostedStat(Stat::Speed) == 114);
}

static void testHpAndStatus() {
    Pokemon p(garchomp, exampleSet());
    CHECK(p.takeDamage(100) == 100);
    CHECK(p.heal(500) == 100);
    CHECK(p.setStatus(Status::Toxic));
    CHECK(!p.setStatus(Status::Burn));
    p.advanceToxicCounter();
    CHECK(p.toxicCounter() == 2);
    p.switchOut();
    CHECK(p.toxicCounter() == 1);

    p.cureStatus();
    CHECK(!p.setStatus(Status::Sleep));
    CHECK(p.setStatus(Status::Sleep, 2));
    p.tickSleep();
    p.switchOut();
    CHECK(p.sleepTurnsLeft() == 2);
    p.tickSleep();
    p.tickSleep();
    CHECK(p.status() == Status::None);

    p.setStatus(Status::Burn);
    p.takeDamage(9999);
    CHECK(p.isFainted());
    CHECK(p.status() == Status::None);
    CHECK(p.heal(10) == 0);
    CHECK(!p.setStatus(Status::Burn));
}

static void testMovesAndSwitching() {
    Pokemon p(garchomp, exampleSet());
    CHECK(p.findMove(200) == 1u);
    CHECK(!p.findMove(1));
    CHECK(p.move(1).maxPp() == 16);
    CHECK(p.usePp(1, 99));
    CHECK(p.move(1).pp() == 0);
    CHECK(!p.usePp(1));
    CHECK(p.hasUsableMove());

    p.setTypes(Type::Water);
    p.setAbility(99);
    p.setItem(5);
    p.volatiles().confusionTurns = 3;
    p.modifyStage(BoostStat::Evasion, 1);
    p.switchOut();
    CHECK(p.hasType(Type::Dragon) && p.hasType(Type::Ground));
    CHECK(p.ability() == 8);
    CHECK(p.item() == 5);
    CHECK(p.volatiles().confusionTurns == 0);
    CHECK(p.stage(BoostStat::Evasion) == 0);
}

static void testPokedex() {
    const auto& dex = pokedex();
    CHECK(dex.size() == 649);
    for (std::size_t i = 0; i < dex.size(); ++i) CHECK(dex[i].id == i + 1);

    const Species& clefairy = dex[35 - 1];
    CHECK(clefairy.type1 == Type::Normal && clefairy.type2 == Type::None);
    const Species& marill = dex[183 - 1];
    CHECK(marill.type1 == Type::Water && marill.type2 == Type::None);
    CHECK(dex[25 - 1].baseStats[index(Stat::Defense)] == 30);
    CHECK(dex[94 - 1].abilities[0] == 26); // Gengar still has Levitate
    CHECK(dex[445 - 1].baseStats == garchomp.baseStats);
}

int main() {
    testPokedex();
    testStats();
    testValidation();
    testStages();
    testHpAndStatus();
    testMovesAndSwitching();
    if (failures == 0) std::cout << "All tests passed\n";
    return failures == 0 ? 0 : 1;
}
