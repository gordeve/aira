#ifndef HAMMURABI_INCLUDE_SAVE_MANAGER_H_
#define HAMMURABI_INCLUDE_SAVE_MANAGER_H_

#include <optional>
#include <string>

#include "game_state.h"

class SaveManager {
 public:
  explicit SaveManager(std::string file_path);

  bool HasSave() const;
  bool Save(const GameState& state) const;
  std::optional<GameState> Load() const;
  void RemoveSave() const;

 private:
  std::string file_path_;
};

#endif  // HAMMURABI_INCLUDE_SAVE_MANAGER_H_