#ifndef HAMMURABI_INCLUDE_SIMULATION_ENGINE_H_
#define HAMMURABI_INCLUDE_SIMULATION_ENGINE_H_

#include <random>

#include "game_state.h"

class SimulationEngine {
 public:
  static constexpr int kTotalRounds = 10;
  static constexpr int kMinLandPrice = 17;
  static constexpr int kMaxLandPrice = 26;
  static constexpr int kMinYieldPerAcre = 1;
  static constexpr int kMaxYieldPerAcre = 6;
  static constexpr int kFoodPerPerson = 20;
  static constexpr int kMaxAcresPerPerson = 10;
  static constexpr int kMaxArrivalsPerRound = 50;
  static constexpr double kMaxRatsShare = 0.07;
  static constexpr double kStarvationDefeatThreshold = 0.45;
  static constexpr double kPlagueProbability = 0.15;

  SimulationEngine();
  explicit SimulationEngine(unsigned int seed);

  void PrepareRound(GameState& state);
  bool ApplyTurn(GameState& state, const PlayerOrder& order);
  bool IsGameFinished(const GameState& state) const;
  double ComputeAverageStarvationRate(const GameState& state) const;
  double ComputeAcresPerPerson(const GameState& state) const;

 private:
  int RandomInt(int min_value, int max_value);
  double RandomReal(double min_value, double max_value);
  bool RollProbability(double probability);

  std::mt19937 rng_;
};

#endif  // HAMMURABI_INCLUDE_SIMULATION_ENGINE_H_