#include <iostream>
#include <optional>
#include <string>

#include "console_ui.h"
#include "game_state.h"
#include "save_manager.h"
#include "simulation_engine.h"
#include "turn_validator.h"

namespace {

constexpr char kSaveFilePath[] = "hammurabi_save.dat";

void RunGame(GameState& state, SimulationEngine& engine,
             TurnValidator& validator, const ConsoleUi& ui,
             const SaveManager& save_manager) {
  while (!engine.IsGameFinished(state)) {
    engine.PrepareRound(state);
    ui.PrintRoundReport(state);

    if (ui.AskQuitAndSave(state, save_manager)) {
      return;
    }

    PlayerOrder order;
    while (true) {
      order = ui.ReadPlayerOrder();
      if (validator.Validate(state, order)) {
        break;
      }
      ui.PrintWarning(validator.last_error());
    }

    const bool survived_turn = engine.ApplyTurn(state, order);
    if (!survived_turn) {
      ui.PrintDefeatByStarvation();
      save_manager.RemoveSave();
      return;
    }
  }

  ui.PrintFinalVerdict(engine, state);
  save_manager.RemoveSave();
}

}  // namespace

int main() {
  // std::ios::sync_with_stdio(false);
  // std::cin.tie(nullptr);

  ConsoleUi ui;
  SaveManager save_manager(kSaveFilePath);
  SimulationEngine engine;
  TurnValidator validator;

  GameState state;
  if (save_manager.HasSave()) {
    if (ui.AskContinueSavedGame()) {
      std::optional<GameState> loaded_state = save_manager.Load();
      if (loaded_state.has_value()) {
        state = *loaded_state;
      } else {
        std::cout << "Файл сохранения повреждён. Начинаем новую игру.\n";
        save_manager.RemoveSave();
      }
    } else {
      save_manager.RemoveSave();
    }
  }

  RunGame(state, engine, validator, ui, save_manager);
  return 0;
}