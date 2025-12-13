#include "Model/manager/LevelManager.hpp"

#include <stdexcept>
#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace model {

LevelManager::LevelManager(const std::string& levelsFile)
    : levelsFile_(levelsFile), currentLevelIndex_(0) {}

void LevelManager::loadLevelInto(std::size_t index, Board& board, model::EntityManager& entityManager) {
  // Open levels file and extract the requested level by index from the top-level
  // "levels" array, then delegate to the utils loader for that single level.
  std::ifstream file(levelsFile_);
  if (!file.is_open()) {
    throw std::runtime_error("Cannot open levels file: " + levelsFile_);
  }

  json j;
  file >> j;

  if (!j.contains("levels") || !j["levels"].is_array()) {
    throw std::runtime_error("Invalid levels file format (missing 'levels' array): " + levelsFile_);
  }

  const nlohmann::basic_json<>& levelsArr = j["levels"];
  if (index >= levelsArr.size()) {
    throw std::out_of_range("Level index out of range: " + std::to_string(index));
  }

  const json& levelObj = levelsArr[index];

  // Before loading, clear existing entities so the new level replaces the old one entirely.
  entityManager.clear();
  // Note: Win status is now managed by GameState, reset in GameManager::loadLevelAtIndex()

  // Pass only the single-level JSON to the loader
  utils::LevelLoader::loadFromJson(levelObj.dump(), board, entityManager);
  currentLevelIndex_ = index;
}

void LevelManager::loadNextInto(Board& board, model::EntityManager& entityManager) {
  loadLevelInto(currentLevelIndex_ + 1, board, entityManager);
}

void LevelManager::restartCurrentInto(Board& board, model::EntityManager& entityManager) {
  loadLevelInto(currentLevelIndex_, board, entityManager);
}

bool LevelManager::hasNextLevel() const {
  try {
    std::ifstream file(levelsFile_);
    if (!file.is_open()) {
      return false;
    }

    json j;
    file >> j;

    if (!j.contains("levels") || !j["levels"].is_array()) {
      return false;
    }

    const json& levelsArr = j["levels"];
    // Check if next level exists
    return (currentLevelIndex_ + 1) < levelsArr.size();
  } catch (...) {
    return false;
  }
}

std::size_t LevelManager::getTotalLevelCount() const {
  try {
    std::ifstream file(levelsFile_);
    if (!file.is_open()) {
      return 0;
    }

    json j;
    file >> j;

    if (!j.contains("levels") || !j["levels"].is_array()) {
      return 0;
    }

    return j["levels"].size();
  } catch (...) {
    return 0;
  }
}

}  // namespace model
