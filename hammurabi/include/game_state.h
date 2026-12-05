#ifndef HAMMURABI_INCLUDE_GAME_STATE_H_
#define HAMMURABI_INCLUDE_GAME_STATE_H_

struct GameState {
  int round = 1;
  int population = 100;
  int wheat = 2800;
  int acres = 1000;
  int land_price = 20;

  int starved_last_round = 0;
  int arrivals_last_round = 0;
  bool plague_last_round = false;
  int harvested_wheat = 0;
  int yield_per_acre = 0;
  int rats_eaten = 0;

  double starvation_rate_sum = 0.0;
  int rounds_completed = 0;
};

struct PlayerOrder {
  int acres_to_buy = 0;
  int acres_to_sell = 0;
  int wheat_for_food = 0;
  int acres_to_plant = 0;
};

#endif  // HAMMURABI_INCLUDE_GAME_STATE_H_