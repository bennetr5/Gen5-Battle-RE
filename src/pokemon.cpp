#include "gen5/pokemon.hpp"
#include "gen5/movedex.hpp"

#include <algorithm>
#include <stdexcept>

namespace gen5 {
namespace {

void require(bool condition, const char* message) {
    if (!condition) throw std::invalid_argument(message);
}

// Returns the nature multiplier in tenths (9, 10 or 11).
int natureTenths(Nature nature, Stat stat) {
    constexpr std::array<Stat, 5> order{Stat::Attack, Stat::Defense, Stat::Speed,
                                        Stat::SpAttack, Stat::SpDefense};
    const auto n = static_cast<std::size_t>(nature);
    const Stat raised = order[n / 5];
    const Stat lowered = order[n % 5];
    if (raised == lowered) return 10;
    if (stat == raised) return 11;
    if (stat == lowered) return 9;
    return 10;
}

int computeStat(Stat stat, int base, int iv, int ev, int level, Nature nature) {
    const int core = (2 * base + iv + (ev / 4)) * level / 100;
    if (stat == Stat::HP) {
        return base == 1 ? 1 : core + level + 10; // base 1 HP is Shedinja
    }
    return (core + 5) * natureTenths(nature, stat) / 10;
}

} // namespace

Pokemon::Pokemon(const Species& species, const PokemonSet& set)
    : species_(species),
      name_(set.nickname.empty() ? species.name : set.nickname),
      level_(set.level),
      gender_(set.gender),
      nature_(set.nature),
      friendship_(set.friendship),
      ivs_(set.ivs),
      evs_(set.evs),
      types_{species.type1, species.type2},
      baseAbility_(set.ability),
      ability_(set.ability),
      item_(set.heldItem),
      moves_(set.moves) {
    require(level_ >= 1 && level_ <= 100, "level must be 1-100");
    require(friendship_ >= 0 && friendship_ <= 255, "friendship must be 0-255");
    require(!moves_.empty() && moves_.size() <= kMaxMoves, "must have 1-4 moves");
    for (std::size_t i = 0; i < moves_.size(); ++i) {
        require(canLearn(species_.id, moves_[i].id()), "species cannot learn move");
        require(findMove(moves_[i].id()) == i, "duplicate move");
    }
    
    int evTotal = 0;
    for (std::size_t i = 0; i < kStatCount; ++i) {
        require(species_.baseStats[i] > 0, "base stats must be positive");
        require(ivs_[i] >= 0 && ivs_[i] <= kMaxIv, "IVs must be 0-31");
        require(evs_[i] >= 0 && evs_[i] <= kMaxEv, "EVs must be 0-255");
        evTotal += evs_[i];
        stats_[i] = computeStat(static_cast<Stat>(i), species_.baseStats[i],
                                ivs_[i], evs_[i], level_, nature_);
    }
    require(evTotal <= kMaxEvTotal, "EV total must be at most 510");

    hp_ = maxHp();
}

bool Pokemon::hasType(Type t) const {
    return t != Type::None && (types_[0] == t || types_[1] == t);
}

int Pokemon::modifyStage(BoostStat s, int delta) {
    int& current = stages_[index(s)];
    const int previous = current;
    current = std::clamp(current + std::clamp(delta, -12, 12), -kMaxStage, kMaxStage);
    return current - previous;
}

int Pokemon::boostedStat(Stat s) const {
    require(s != Stat::HP, "HP has no stage");
    // BoostStat is Stat without HP, so indexes are offset by one.
    const int stage = stages_[index(s) - 1];
    return stat(s) * (2 + std::max(stage, 0)) / (2 - std::min(stage, 0));
}

int Pokemon::takeDamage(int amount) {
    const int lost = std::clamp(amount, 0, hp_);
    hp_ -= lost;
    if (isFainted()) {
        cureStatus();
        clearTemporaryState();
    }
    return lost;
}

int Pokemon::heal(int amount) {
    if (isFainted()) return 0;
    const int restored = std::clamp(amount, 0, maxHp() - hp_);
    hp_ += restored;
    return restored;
}

bool Pokemon::setStatus(Status s, int sleepTurns) {
    if (isFainted() || status_ != Status::None || s == Status::None) return false;
    if (s == Status::Sleep) {
        if (sleepTurns <= 0) return false;
        sleepDuration_ = sleepTurnsLeft_ = sleepTurns;
    }
    if (s == Status::Toxic) toxicCounter_ = 1;
    status_ = s;
    return true;
}

void Pokemon::cureStatus() {
    status_ = Status::None;
    sleepDuration_ = sleepTurnsLeft_ = 0;
    toxicCounter_ = 0;
}

void Pokemon::tickSleep() {
    if (status_ == Status::Sleep && --sleepTurnsLeft_ <= 0) cureStatus();
}

void Pokemon::advanceToxicCounter() {
    // Damage is counter/16 of max HP, so it stops growing at 15.
    if (status_ == Status::Toxic) toxicCounter_ = std::min(toxicCounter_ + 1, 15);
}

std::optional<std::size_t> Pokemon::findMove(MoveId id) const {
    for (std::size_t i = 0; i < moves_.size(); ++i) {
        if (moves_[i].id() == id) return i;
    }
    return std::nullopt;
}

void Pokemon::addMove(std::string_view name) {
    require(moves_.size() < kMaxMoves, "all move slots are full");
    const auto& dex = movedex();
    const auto data = std::find_if(dex.begin(), dex.end(),
                                   [&](const MoveData& m) { return m.name == name; });
    require(data != dex.end(), "unknown move");
    require(canLearn(species_.id, data->id), "species cannot learn move");
    require(!findMove(data->id), "duplicate move");
    moves_.emplace_back(*data);
}

bool Pokemon::usePp(std::size_t slot, int amount) {
    return moves_.at(slot).use(amount);
}

bool Pokemon::hasUsableMove() const {
    return std::any_of(moves_.begin(), moves_.end(),
                       [](const Move& m) { return m.pp() > 0; });
}

void Pokemon::switchOut() {
    clearTemporaryState();
    // Gen 5: both the Toxic and sleep counters start over after switching.
    if (status_ == Status::Toxic) toxicCounter_ = 1;
    sleepTurnsLeft_ = sleepDuration_;
}

void Pokemon::clearTemporaryState() {
    resetStages();
    volatiles_ = VolatileState{};
    types_ = {species_.type1, species_.type2};
    ability_ = baseAbility_;
}

} // namespace gen5
