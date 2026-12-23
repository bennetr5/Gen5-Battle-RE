#pragma once

#include "gen5/move.hpp"

#include <array>
#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace gen5 {

struct Species {
    SpeciesId id = 0; // Pokedex Number
    std::string name;
    Type type1 = Type::Normal;
    Type type2 = Type::None;
    StatArray baseStats{};
    int weightHg = 0;
    std::array<AbilityId, 3> abilities{}; // slot 1, slot 2, hidden
};

struct PokemonSet {
    std::string nickname; // empty: use the species name
    int level = 100;
    Gender gender = Gender::Genderless;
    Nature nature = Nature::Hardy;
    StatArray ivs{31, 31, 31, 31, 31, 31};
    StatArray evs{}; // Sum of EV array cannot be over 255
    AbilityId ability = 0;
    ItemId heldItem = 0;
    int friendship = 255;
    std::vector<Move> moves;
};

// Cleared on switch out.
struct VolatileState {
    int confusionTurns = 0;
    int substituteHp = 0;
    int tauntTurns = 0;
    int encoreTurns = 0;
    int disableTurns = 0;
    MoveId encoredMove = 0;
    MoveId disabledMove = 0;
    MoveId choiceLockedMove = 0;
    MoveId chargingMove = 0; // Fly, Solar Beam, etc.
    MoveId lastMove = 0;
    int turnsActive = 0;    // Fake Out, Speed Boost
    int protectCounter = 0; // consecutive Protect/Detect uses
    bool flinched = false;
    bool mustRecharge = false;
    bool infatuated = false;
    bool leechSeeded = false;
    bool tormented = false;
    bool taunted = false;
};

class Pokemon {
public:
    static constexpr int kMaxMoves = 4;
    static constexpr int kMaxStage = 6;
    static constexpr int kMaxIv = 31;
    static constexpr int kMaxEv = 255;
    static constexpr int kMaxEvTotal = 510;

    // Throws std::invalid_argument if the set is not legal.
    Pokemon(const Species& species, const PokemonSet& set);

    SpeciesId speciesId() const { return species_.id; }
    const Species& species() const { return species_; }
    const std::string& name() const { return name_; }
    int level() const { return level_; }
    Gender gender() const { return gender_; }
    Nature nature() const { return nature_; }
    int friendship() const { return friendship_; }
    int iv(Stat s) const { return ivs_[index(s)]; }
    int ev(Stat s) const { return evs_[index(s)]; }

    Type type1() const { return types_[0]; }
    Type type2() const { return types_[1]; }
    bool hasType(Type t) const;
    void setTypes(Type first, Type second = Type::None) { types_ = {first, second}; }
    AbilityId ability() const { return ability_; }
    void setAbility(AbilityId a) { ability_ = a; } // reverts on switch out
    ItemId item() const { return item_; }
    void setItem(ItemId i) { item_ = i; } // persists through switching
    int weightHg() const { return species_.weightHg; }

    int stat(Stat s) const { return stats_[index(s)]; } // ignores stages
    int stage(BoostStat s) const { return stages_[index(s)]; }
    // Returns the change actually applied after clamping to [-6, +6].
    int modifyStage(BoostStat s, int delta);
    void resetStages() { stages_.fill(0); }
    // Stat with its stage applied. Item, ability and status modifiers belong
    // to the battle engine. Not valid for HP.
    int boostedStat(Stat s) const;

    int hp() const { return hp_; }
    int maxHp() const { return stats_[index(Stat::HP)]; }
    bool isFainted() const { return hp_ == 0; }
    int takeDamage(int amount); // returns HP actually lost
    int heal(int amount);       // returns HP actually restored; never revives

    Status status() const { return status_; }
    // Fails if fainted or already statused. Sleep needs sleepTurns > 0.
    // Type and ability immunities are checked by the battle engine.
    bool setStatus(Status s, int sleepTurns = 0);
    void cureStatus();
    int sleepTurnsLeft() const { return sleepTurnsLeft_; }
    void tickSleep();           // wakes up when the counter reaches 0
    int toxicCounter() const { return toxicCounter_; }
    void advanceToxicCounter(); // no effect unless badly poisoned

    std::size_t moveCount() const { return moves_.size(); }
    const Move& move(std::size_t slot) const { return moves_.at(slot); }
    std::optional<std::size_t> findMove(MoveId id) const;
    // Throws std::invalid_argument if the name is unknown, the species cannot
    // learn it, it is already known or all slots are full.
    void addMove(std::string_view name);
    // Removes up to `amount` PP (2 under Pressure). False if none was left.
    bool usePp(std::size_t slot, int amount = 1);
    bool hasUsableMove() const; // false means Struggle

    VolatileState& volatiles() { return volatiles_; }
    const VolatileState& volatiles() const { return volatiles_; }

    void switchOut();

private:
    void clearTemporaryState();

    Species species_;
    std::string name_;
    int level_;
    Gender gender_;
    Nature nature_;
    int friendship_;
    StatArray ivs_;
    StatArray evs_;
    StatArray stats_{};

    std::array<Type, 2> types_;
    AbilityId baseAbility_;
    AbilityId ability_;
    ItemId item_;
    std::vector<Move> moves_;

    int hp_ = 0;
    Status status_ = Status::None;
    int sleepDuration_ = 0;
    int sleepTurnsLeft_ = 0;
    int toxicCounter_ = 0;
    std::array<int, kBoostCount> stages_{};
    VolatileState volatiles_;
};

} // namespace gen5
