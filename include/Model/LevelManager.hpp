#ifndef MODEL_LEVELMANAGER_HPP
#define MODEL_LEVELMANAGER_HPP

#include <string>

#include "Model/Board.hpp"

namespace model {

class LevelManager {
 public:
  LevelManager(const std::string& levelsFile);

  Board loadLevel(std::size_t index);
  Board loadNextLevel();
  Board restartCurrentLevel();

  std::size_t getCurrentLevelIndex() const { return currentLevelIndex_; }
  bool hasNextLevel() const;

 private:
  std::string levelsFile_;
  std::size_t currentLevelIndex_;
};

}  // namespace model

#endif  // MODEL_LEVELMANAGER_HPP
