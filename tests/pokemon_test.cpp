#include "gen5/command.hpp"
#include "gen5/movedex.hpp"
#include "gen5/pokedex.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>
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
    PokemonSet set = exampleSet();
    set.moves = {Move(movedex()[10 - 1])}; // Scratch
    CHECK(Pokemon(shedinja, set).maxHp() == 1);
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
    set = exampleSet();
    set.moves.push_back(set.moves[0]);
    CHECK(rejects(set));
    set = exampleSet();
    set.moves.push_back(Move(movedex()[57 - 1])); // Surf
    CHECK(!rejects(set));
    set.moves.push_back(Move(movedex()[105 - 1])); // Recover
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

static bool rejectsAdd(Pokemon& p, const char* name) {
    try {
        p.addMove(name);
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

static void testAddMove() {
    Pokemon p(garchomp, exampleSet());
    CHECK(rejectsAdd(p, "Not A Move"));
    CHECK(rejectsAdd(p, "Recover"));
    CHECK(rejectsAdd(p, "Earthquake"));
    p.addMove("Surf");
    CHECK(p.moveCount() == 3 && p.move(2).id() == 57);
    CHECK(p.move(2).pp() == p.move(2).maxPp());
    p.addMove("Dragon Claw");
    CHECK(rejectsAdd(p, "Fire Blast"));
    CHECK(p.moveCount() == 4);
}

static bool rejectsCreate(const char* args) {
    try {
        createPokemon(args);
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

static void testCreate() {
    const Pokemon p = createPokemon("garchomp 50 earthquake \"Dragon Claw\" swords-dance");
    CHECK(p.speciesId() == 445 && p.level() == 50 && p.moveCount() == 3);
    CHECK(createPokemon("Garchomp 1 Surf").level() == 1);
    CHECK(createPokemon("Garchomp 100 Surf").level() == 100);
    CHECK(createPokemon("nidoran-f 5 Scratch").speciesId() == 29);
    CHECK(createPokemon("nidoran-m 5 Peck").speciesId() == 32);
    CHECK(createPokemon("\"Mr. Mime\" 5 Psychic").speciesId() == 122);

    CHECK(rejectsCreate(""));
    CHECK(rejectsCreate("Garchomp 50"));
    CHECK(rejectsCreate("Garchomp 50 Surf Earthquake Outrage Crunch Slash"));
    CHECK(rejectsCreate("Agumon 50 Surf"));
    CHECK(rejectsCreate("Garchomp 0 Surf"));
    CHECK(rejectsCreate("Garchomp 101 Surf"));
    CHECK(rejectsCreate("Garchomp 5x Surf"));
    CHECK(rejectsCreate("Garchomp 99999999999 Surf"));
    CHECK(rejectsCreate("Garchomp 50 Splashy"));
    CHECK(rejectsCreate("Garchomp 50 Recover"));
    CHECK(rejectsCreate("Garchomp 50 Surf surf"));
}

static void testRunCommand() {
    std::ostringstream out;
    PokemonBox box;
    CHECK(runCommand("", box, out) && out.str().empty());
    CHECK(runCommand("/dex", box, out));
    CHECK(out.str().find("Genesect") != std::string::npos);
    out.str("");
    CHECK(runCommand("/create Garchomp 101 Surf", box, out));
    CHECK(out.str() == "Error: level must be 1-100\n\n");
    out.str("");
    CHECK(runCommand("/moves mr. mime", box, out));
    CHECK(out.str().starts_with("Mr. Mime Learnset"));
    CHECK(out.str().find("Psychic") != std::string::npos);
    out.str("");
    CHECK(runCommand("/moves Agumon", box, out));
    CHECK(out.str() == "Error: unknown Pokemon: Agumon\n\n");
    out.str("");
    CHECK(runCommand("/moves", box, out));
    CHECK(out.str() == "Error: usage: /moves <pokemon>\n\n");
    CHECK(!runCommand("/quit", box, out));
}

static void testPokemonBox() {
    std::ostringstream out;
    PokemonBox box;
    const auto run = [&](const std::string& line) {
        out.str("");
        runCommand(line, box, out);
        return out.str();
    };

    CHECK(run("/createdpokemon") == "No Pokemon created yet.\n\n");
    CHECK(run("/create Garchomp 50 Surf").starts_with("#1 Garchomp Lv. 50"));
    CHECK(run("/create Garchomp 60 Surf").starts_with("#2 Garchomp Lv. 60"));
    run("/create Garchomp 101 Surf");
    CHECK(box.pokemon.size() == 2);
    CHECK(run("/removepokemon 2") == "Removed #2 Garchomp\n\n");
    CHECK(run("/create Garchomp 70 Surf").starts_with("#3 "));

    const std::string list = run("/createdpokemon");
    CHECK(list.find("#1 ") != std::string::npos);
    CHECK(list.find("#2 ") == std::string::npos);
    CHECK(list.find("#3 ") != std::string::npos);

    CHECK(run("/removepokemon 2") == "Error: no Pokemon with ID 2\n\n");
    CHECK(run("/removepokemon 1x") == "Error: no Pokemon with ID 1x\n\n");
    CHECK(run("/removepokemon") == "Error: usage: /removepokemon <pkmnID>\n\n");
    CHECK(run("/removepokemon 1 3") == "Error: usage: /removepokemon <pkmnID>\n\n");
    CHECK(box.pokemon.size() == 2);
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

static void testMovedex() {
    const auto& dex = movedex();
    CHECK(dex.size() == 559);
    for (std::size_t i = 0; i < dex.size(); ++i) {
        CHECK(dex[i].id == i + 1);
        Move{dex[i]};
    }

    // Values that later generations changed.
    CHECK(dex[53 - 1].power == 95);          // Flamethrower
    CHECK(dex[33 - 1].power == 50);          // Tackle
    CHECK(dex[204 - 1].type == Type::Normal); // Charm
    CHECK(dex[9 - 1].isPunch && dex[9 - 1].contact); // Thunder Punch

    CHECK(dex[295 - 1].power == 70);    // Luster Purge
    CHECK(dex[502 - 1].priority == 1);  // Ally Switch
    CHECK(dex[515 - 1].contact);        // Final Gambit

    CHECK(canLearn(445, 89));  // Garchomp, Earthquake
    CHECK(!canLearn(129, 89)); // Magikarp
    for (MoveId id : learnset(4)) CHECK(canLearn(6, id));
    const auto sketchers = learners(166);
    CHECK(sketchers.size() == 1 && sketchers[0] == 235);
    for (const Species& s : pokedex()) {
        CHECK(!learnset(s.id).empty());
        CHECK(std::is_sorted(learnset(s.id).begin(), learnset(s.id).end()));
    }
}

int main() {
    testMovedex();
    testAddMove();
    testPokedex();
    testCreate();
    testRunCommand();
    testPokemonBox();
    testStats();
    testValidation();
    testStages();
    testHpAndStatus();
    testMovesAndSwitching();
    if (failures == 0) std::cout << "All tests passed\n";
    return failures == 0 ? 0 : 1;
}
