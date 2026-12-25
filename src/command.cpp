#include "gen5/command.hpp"
#include "gen5/movedex.hpp"
#include "gen5/pokedex.hpp"

#include <algorithm>
#include <charconv>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace gen5 {
namespace {

void printPokemon(const Pokemon& p, std::ostream& out) {
    out << p.name() << " Lv. " << p.level() << " [" << toString(p.type1());
    if (p.type2() != Type::None) out << '/' << toString(p.type2());
    out << "] HP " << p.stat(Stat::HP)
        << " Atk " << p.stat(Stat::Attack)
        << " Def " << p.stat(Stat::Defense)
        << " SpA " << p.stat(Stat::SpAttack)
        << " SpD " << p.stat(Stat::SpDefense)
        << " Spe " << p.stat(Stat::Speed)
        << " Moveset ";
    for (std::size_t i = 0; i < p.moveCount(); ++i) {
        out << (i ? ", " : "") << p.move(i).name();
    }
    out << '\n';
}

void printCreated(const PokemonBox& box, std::ostream& out) {
    if (box.pokemon.empty()) out << "No Pokemon created yet.\n";
    for (const auto& [id, pokemon] : box.pokemon) {
        out << '#' << id << ' ';
        printPokemon(pokemon, out);
    }
}

void removePokemon(const std::string& args, PokemonBox& box, std::ostream& out) {
    std::istringstream stream(args);
    std::string word, extra;
    if (!(stream >> word) || stream >> extra) {
        throw std::invalid_argument("usage: /removepokemon <pkmnID>");
    }

    int id = 0;
    const char* end = word.data() + word.size();
    const auto [parsed, error] = std::from_chars(word.data(), end, id);
    const auto found = box.pokemon.find(id);
    if (error != std::errc{} || parsed != end || found == box.pokemon.end()) {
        throw std::invalid_argument("no Pokemon with ID " + word);
    }

    out << "Removed #" << id << ' ' << found->second.name() << '\n';
    box.pokemon.erase(found);
}

void printMoveset(const std::string& pName, std::ostream& out) {
    if (pName.find_first_not_of(" \t") == std::string::npos) {
        throw std::invalid_argument("usage: /moves <pokemon>");
    }
    const Species* species = findSpeciesByName(pName);
    if (!species) {
        throw std::invalid_argument(
            "unknown Pokemon: " + pName.substr(pName.find_first_not_of(" \t")));
    }

    std::vector<MoveData> moves;
    for (MoveId id : learnset(species->id)) moves.push_back(movedex()[id - 1]);
    std::sort(moves.begin(), moves.end(),
              [](const MoveData& a, const MoveData& b) { return a.name < b.name; });

    const auto orDash = [](int value) {
        return value ? std::to_string(value) : std::string{"-"};
    };

    out << species->name << " Learnset (" << moves.size() << " moves)\n"
        << "Move            Type      Category  Pow Acc  PP\n";
    for (const MoveData& m : moves) {
        const char* category = m.category == MoveCategory::Physical ? "Physical"
                             : m.category == MoveCategory::Special  ? "Special"
                                                                    : "Status";
        out << std::left << std::setw(16) << m.name
            << std::setw(10) << toString(m.type)
            << std::setw(8) << category << std::right
            << std::setw(5) << orDash(m.power)
            << std::setw(4) << orDash(m.accuracy)
            << std::setw(4) << m.pp << '\n';
    }
}

void printDex(std::ostream& out) {
    // setw counts bytes, so widen it for the multibyte characters in some names.
    const auto width = [](const std::string& s, int columns) {
        return columns + static_cast<int>(std::count_if(
            s.begin(), s.end(), [](char c) { return (c & 0xC0) == 0x80; }));
    };

    out << "No.  Name         Type              HP Atk Def SpA SpD Spe\n";
    for (const Species& s : pokedex()) {
        std::string type{toString(s.type1)};
        if (s.type2 != Type::None) type += "/" + std::string{toString(s.type2)};

        out << std::right << std::setfill('0') << std::setw(3) << s.id
            << std::setfill(' ') << "  " << std::left
            << std::setw(width(s.name, 13)) << s.name
            << std::setw(16) << type << std::right;
        for (int stat : s.baseStats) out << std::setw(4) << stat;
        out << '\n';
    }
}

} // namespace

Pokemon createPokemon(const std::string& args) {
    std::istringstream stream(args);
    std::vector<std::string> words;
    for (std::string word; stream >> std::quoted(word);) words.push_back(word);

    if (words.size() < 3 || words.size() > 2 + Pokemon::kMaxMoves) {
        throw std::invalid_argument(
            "usage: /create <pokemon> <level> <move1> [move2] [move3] [move4]");
    }

    const Species* species = findSpeciesByName(words[0]);
    if (!species) throw std::invalid_argument("unknown Pokemon: " + words[0]);

    PokemonSet set;
    set.ability = species->abilities[0];

    const char* end = words[1].data() + words[1].size();
    const auto [parsed, error] = std::from_chars(words[1].data(), end, set.level);
    if (error != std::errc{} || parsed != end) {
        throw std::invalid_argument("level must be 1-100");
    }

    for (std::size_t i = 2; i < words.size(); ++i) {
        const MoveData* move = findMoveByName(words[i]);
        if (!move) throw std::invalid_argument("unknown move: " + words[i]);
        set.moves.emplace_back(*move);
    }

    return Pokemon(*species, set);
}

void printHelp(std::ostream& out) {
    out << "/create <pokemon> <level> <move1> [... move4]     Create a Pokemon with a specified level and moveset.\n"
           "/createdpokemon                                   List the Pokemon you have created.\n"
           "/removepokemon <pkmnID>                           Remove a created Pokemon by its ID.\n"
           "/dex                                              List all Pokemon in the Gen 5 Pokedex.\n"
           "/moves <pokemon>                                  List the learnset of a specified Pokemon.\n"
           "/quit, /exit                                      Exit the program.\n"
           "/about                                            About the application.\n" 
           "/help                                             List all commands.\n";
}

void about(std::ostream& out) {
    out << "We are a terminal based battle simulator based on Generation 5 Battle Mechanics!\n"
        << "Found a bug or request a feature? Create an issue here: https://github.com/bennetr5/Gen5-Battle-RE\n";
}

bool runCommand(const std::string& line, PokemonBox& box, std::ostream& out) {
    std::istringstream stream(line);
    std::string command, args;
    stream >> command;
    std::getline(stream, args);

    if (command == "/quit" || command == "/exit") return false;
    if (command == "/help") {
        printHelp(out);
    }
    else if (command == "/about") {
        about(out);
    }
    else if (command == "/dex") {
        printDex(out);
    } 
    else if (command == "/createdpokemon") {
        printCreated(box, out);
    }
    else if (command == "/create" || command == "/moves" || command == "/removepokemon") {
        try {         
            if (command == "/create") {
                const int id = box.nextId;
                const auto added = box.pokemon.emplace(id, createPokemon(args)).first;
                ++box.nextId;
                out << '#' << id << ' ';
                printPokemon(added->second, out);
            } else if (command == "/removepokemon") {
                removePokemon(args, box, out);
            } else {
                printMoveset(args, out);
            }
        } catch (const std::invalid_argument& e) {
            out << "Error: " << e.what() << '\n';
        }
    } 
    else if (!command.empty()) {
        out << "unknown command: " << command << '\n';
    }
    if (!command.empty()) out << '\n';
    return true;
}

} // namespace gen5
