#pragma once

#include "gen5/types.hpp"

#include <string>

namespace gen5 {

enum class MoveCategory : std::uint8_t { Physical, Special, Status };

struct MoveData {
    MoveId id = 0;
    std::string name;
    Type type = Type::None;
    MoveCategory category = MoveCategory::Status;
    int power = 0;    // 0: no fixed power
    int accuracy = 0; // 0: skips the accuracy check
    int pp = 0;
    int priority = 0;
    bool contact = false;
    bool isPunch = false;
};

class Move {
public:
    static constexpr int kMaxPpUps = 3;

    // Throws std::invalid_argument if the data or PP Up count is invalid.
    explicit Move(MoveData data, int ppUps = kMaxPpUps);

    MoveId id() const { return data_.id; }
    const std::string& name() const { return data_.name; }
    Type type() const { return data_.type; }
    MoveCategory category() const { return data_.category; }
    int power() const { return data_.power; }
    int accuracy() const { return data_.accuracy; }
    int priority() const { return data_.priority; }
    bool makesContact() const { return data_.contact; }
    bool isPunch() const { return data_.isPunch; }

    int pp() const { return pp_; }
    int maxPp() const { return maxPp_; }
    // Removes up to `amount` PP. False if none was left.
    bool use(int amount = 1);
    void restorePp(int amount);

private:
    MoveData data_;
    int maxPp_;
    int pp_;
};

} // namespace gen5
