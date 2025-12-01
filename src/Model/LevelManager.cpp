#include "Model/LevelManager.hpp"

#include <stdexcept>

#include "Model/LevelLoader.hpp"

namespace model {

LevelManager::LevelManager(const std::string& levelsFile)
    : levelsFile_(levelsFile), currentLevelIndex_(0) {}

Board LevelManager::loadLevel(std::size_t index) {
  Board board = LevelLoader::loadLevelFromFileByIndex(levelsFile_, index);
  currentLevelIndex_ = index;
  return board;
}

Board LevelManager::loadNextLevel() {
  return loadLevel(currentLevelIndex_ + 1);
}

Board LevelManager::restartCurrentLevel() {
  return loadLevel(currentLevelIndex_);
}

bool LevelManager::hasNextLevel() const {
  try {
    LevelLoader::loadLevelFromFileByIndex(levelsFile_, currentLevelIndex_ + 1);
    return true;
  } catch (...) {
    return false;
  }
}

}  // namespace model
