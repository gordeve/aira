#include "save_manager.h"

#include <cstdio>
#include <fstream>

SaveManager::SaveManager(std::string file_path)
    : file_path_(std::move(file_path)) {}

bool SaveManager::HasSave() const {
  std::ifstream in(file_path_);
  return in.good();
}

bool SaveManager::Save(const GameState& state) const {
  std::ofstream out(file_path_, std::ios::trunc);
  if (!out.is_open()) {
    return false;
  }

  out << state.round << ' ' << state.population << ' ' << state.wheat << ' '
      << state.acres << ' ' << state.land_price << ' '
      << state.starved_last_round << ' ' << state.arrivals_last_round << ' '
      << state.plague_last_round << ' ' << state.harvested_wheat << ' '
      << state.yield_per_acre << ' ' << state.rats_eaten << ' '
      << state.starvation_rate_sum << ' ' << state.rounds_completed << '\n';

  return out.good();
}

std::optional<GameState> SaveManager::Load() const {
  std::ifstream in(file_path_);
  if (!in.is_open()) {
    return std::nullopt;
  }

  GameState loaded;
  in >> loaded.round >> loaded.population >> loaded.wheat >> loaded.acres >>
      loaded.land_price >> loaded.starved_last_round >>
      loaded.arrivals_last_round >> loaded.plague_last_round >>
      loaded.harvested_wheat >> loaded.yield_per_acre >> loaded.rats_eaten >>
      loaded.starvation_rate_sum >> loaded.rounds_completed;

  if (in.fail() || loaded.round < 1 || loaded.population < 0) {
    return std::nullopt;
  }

  return loaded;
}

void SaveManager::RemoveSave() const {
  std::remove(file_path_.c_str());
}