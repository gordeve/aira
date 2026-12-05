#ifndef HAMMURABI_INCLUDE_TURN_VALIDATOR_H_
#define HAMMURABI_INCLUDE_TURN_VALIDATOR_H_

#include <string>

#include "game_state.h"

class TurnValidator {
 public:
  bool Validate(const GameState& state, const PlayerOrder& order) {
    if (order.acres_to_buy < 0 || order.acres_to_sell < 0 ||
        order.wheat_for_food < 0 || order.acres_to_plant < 0) {
      return Fail("Значения не могут быть отрицательными!");
    }

    if (order.acres_to_buy > 0 && order.acres_to_sell > 0) {
      return Fail("Нельзя одновременно покупать и продавать землю!");
    }

    if (order.acres_to_sell > state.acres) {
      return Fail("Недостаточно земли для продажи!");
    }

    const int acres_after_trade =
        state.acres + order.acres_to_buy - order.acres_to_sell;
    if (order.acres_to_plant > acres_after_trade) {
      return Fail("Недостаточно земли для посева!");
    }

    const int max_plantable_acres = state.population * 10;
    if (order.acres_to_plant > max_plantable_acres) {
      return Fail("Жители не успеют обработать столько земли!");
    }

    const long long buy_cost =
        static_cast<long long>(order.acres_to_buy) * state.land_price;
    const long long sell_income =
        static_cast<long long>(order.acres_to_sell) * state.land_price;
    const long long seed_half_bushels =
        static_cast<long long>(order.acres_to_plant);
    const long long food_half_bushels =
        static_cast<long long>(order.wheat_for_food) * 2;
    const long long total_half_bushels =
        (static_cast<long long>(state.wheat) + sell_income - buy_cost) * 2;

    if (total_half_bushels < 0) {
      return Fail("Не хватает пшеницы на покупку земли.");
    }
    if (food_half_bushels + seed_half_bushels > total_half_bushels) {
      return Fail("Не хватает пшеницы на еду и посев.");
    }

    last_error_.clear();
    return true;
  }

  const std::string& last_error() const {
    return last_error_;
  }

 private:
  bool Fail(const std::string& message) {
    last_error_ = message;
    return false;
  }

  std::string last_error_;
};

#endif  // HAMMURABI_INCLUDE_TURN_VALIDATOR_H_