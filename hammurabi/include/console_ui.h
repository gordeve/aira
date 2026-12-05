#ifndef HAMMURABI_INCLUDE_CONSOLE_UI_H_
#define HAMMURABI_INCLUDE_CONSOLE_UI_H_

#include <string>

#include "game_state.h"
#include "save_manager.h"
#include "simulation_engine.h"

class ConsoleUi {
 public:
  bool AskContinueSavedGame() const;
  bool AskQuitAndSave(const GameState& state,
                      const SaveManager& save_manager) const;
  void PrintRoundReport(const GameState& state) const;
  PlayerOrder ReadPlayerOrder() const;
  void PrintWarning(const std::string& message) const;
  void PrintDefeatByStarvation() const;
  void PrintFinalVerdict(const SimulationEngine& engine,
                         const GameState& state) const;

 private:
  int ReadInt(const std::string& prompt) const;
  void ClearBadInput() const;
};

#endif  // HAMMURABI_INCLUDE_CONSOLE_UI_H_