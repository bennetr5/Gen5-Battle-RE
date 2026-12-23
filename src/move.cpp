#include "gen5/move.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace gen5 {

Move::Move(MoveData data, int ppUps) : data_(std::move(data)) {
    if (data_.pp <= 0 || data_.power < 0 || data_.accuracy < 0 ||
        data_.accuracy > 100 || ppUps < 0 || ppUps > kMaxPpUps) {
        throw std::invalid_argument("invalid move");
    }
    maxPp_ = data_.pp + data_.pp / 5 * ppUps;
    pp_ = maxPp_;
}

bool Move::use(int amount) {
    if (pp_ <= 0) return false;
    pp_ -= std::clamp(amount, 0, pp_);
    return true;
}

void Move::restorePp(int amount) {
    pp_ += std::clamp(amount, 0, maxPp_ - pp_);
}

} // namespace gen5
