#include "simulation_engine.h"

#include <algorithm>
#include <cmath>

SimulationEngine::SimulationEngine() {
  std::random_device rd;
  rng_.seed(rd());
}

SimulationEngine::SimulationEngine(unsigned int seed) : rng_(seed) {}

int SimulationEngine::RandomInt(int min_value, int max_value) {
  std::uniform_int_distribution<int> dist(min_value, max_value);
  return dist(rng_);
}

double SimulationEngine::RandomReal(double min_value, double max_value) {
  std::uniform_real_distribution<double> dist(min_value, max_value);
  return dist(rng_);
}

bool SimulationEngine::RollProbability(double probability) {
  return RandomReal(0.0, 1.0) < probability;
}

void SimulationEngine::PrepareRound(GameState& state) {
  state.land_price = RandomInt(kMinLandPrice, kMaxLandPrice);
}

bool SimulationEngine::ApplyTurn(GameState& state, const PlayerOrder& order) {
  // buy & sell
  const int buy_cost = order.acres_to_buy * state.land_price;
  const int sell_income = order.acres_to_sell * state.land_price;
  state.acres += order.acres_to_buy - order.acres_to_sell;
  state.wheat += sell_income - buy_cost;

  // plant & harvest
  const int seed_cost = static_cast<int>(std::ceil(order.acres_to_plant * 0.5));
  state.wheat -= seed_cost;
  if (state.wheat < 0) {
    state.wheat = 0;
  }

  state.yield_per_acre = RandomInt(kMinYieldPerAcre, kMaxYieldPerAcre);
  state.harvested_wheat = order.acres_to_plant * state.yield_per_acre;
  state.wheat += state.harvested_wheat;

  // rats
  const double max_rats_eaten = static_cast<double>(state.wheat) * kMaxRatsShare;
  state.rats_eaten =
      static_cast<int>(RandomReal(0.0, std::max(0.0, max_rats_eaten)));
  state.rats_eaten = std::min(state.rats_eaten, state.wheat);
  state.wheat -= state.rats_eaten;

  // eat & starve
  const int population_before_turn = state.population;
  const int fed_people =
      std::min(population_before_turn, order.wheat_for_food / kFoodPerPerson);
  const int food_consumed = fed_people * kFoodPerPerson;
  state.wheat -= food_consumed;
  state.starved_last_round = std::max(0, population_before_turn - fed_people);

  if (population_before_turn > 0) {
    const double round_starvation_rate =
        (static_cast<double>(state.starved_last_round) * 100.0) /
        static_cast<double>(population_before_turn);
    state.starvation_rate_sum += round_starvation_rate;
    state.rounds_completed += 1;

    if (static_cast<double>(state.starved_last_round) >
        static_cast<double>(population_before_turn) *
            kStarvationDefeatThreshold) {
      state.population = population_before_turn - state.starved_last_round;
      return false;
    }
  }

  // arrival
  const double raw_arrivals =
      static_cast<double>(state.starved_last_round) / 2.0 +
      static_cast<double>(5 - state.yield_per_acre) *
          static_cast<double>(state.wheat) / 600.0 +
      1.0;
  const int clamped_arrivals =
      std::clamp(static_cast<int>(raw_arrivals), 0, kMaxArrivalsPerRound);
  state.arrivals_last_round = clamped_arrivals;

  state.population =
      population_before_turn - state.starved_last_round + clamped_arrivals;

  // plague
  state.plague_last_round = RollProbability(kPlagueProbability);
  if (state.plague_last_round) {
    state.population /= 2;
  }

  state.round += 1;
  return true;
}

bool SimulationEngine::IsGameFinished(const GameState& state) const {
  return state.round > kTotalRounds;
}

double SimulationEngine::ComputeAverageStarvationRate(
    const GameState& state) const {
  if (state.rounds_completed <= 0) {
    return 0.0;
  }
  return state.starvation_rate_sum / static_cast<double>(state.rounds_completed);
}

double SimulationEngine::ComputeAcresPerPerson(const GameState& state) const {
  if (state.population <= 0) {
    return 0.0;
  }
  return static_cast<double>(state.acres) /
         static_cast<double>(state.population);
}