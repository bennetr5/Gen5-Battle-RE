#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace gen5 {

enum class Type : std::uint8_t {
    None,
    Normal, Fire, Water, Electric, Grass, Ice, Fighting, Poison, Ground,
    Flying, Psychic, Bug, Rock, Ghost, Dragon, Dark, Steel
};

enum class Stat : std::uint8_t { HP, Attack, Defense, SpAttack, SpDefense, Speed };
inline constexpr std::size_t kStatCount = 6;

enum class BoostStat : std::uint8_t {
    Attack, Defense, SpAtk, SpDef, Speed, Accuracy, Evasion
};
inline constexpr std::size_t kBoostCount = 7;

// Ordered as in the games: (raised * 5 + lowered) over Atk, Def, Spe, SpA, SpD.
enum class Nature : std::uint8_t {
    Hardy, Lonely, Brave, Adamant, Naughty,
    Bold, Docile, Relaxed, Impish, Lax,
    Timid, Hasty, Serious, Jolly, Naive,
    Modest, Mild, Quiet, Bashful, Rash,
    Calm, Gentle, Sassy, Careful, Quirky
};

enum class Status : std::uint8_t {
    None, Burn, Freeze, Paralysis, Poison, Toxic, Sleep, Confusion
};

enum class Gender : std::uint8_t { Genderless, Male, Female };

// 0 means none.
using SpeciesId = std::uint16_t;
using MoveId = std::uint16_t;
using AbilityId = std::uint16_t;
using ItemId = std::uint16_t;

using StatArray = std::array<int, kStatCount>;

constexpr std::size_t index(Stat s) { return static_cast<std::size_t>(s); }
constexpr std::size_t index(BoostStat s) { return static_cast<std::size_t>(s); }

constexpr std::string_view toString(Type t) {
    constexpr std::array<std::string_view, 18> names{
        "None", "Normal", "Fire", "Water", "Electric", "Grass", "Ice",
        "Fighting", "Poison", "Ground", "Flying", "Psychic", "Bug", "Rock",
        "Ghost", "Dragon", "Dark", "Steel"};
    return names[static_cast<std::size_t>(t)];
}

} // namespace gen5
