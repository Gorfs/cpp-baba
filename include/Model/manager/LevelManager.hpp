#ifndef MODEL_LEVELMANAGER_HPP
#define MODEL_LEVELMANAGER_HPP

#include <string>

#include "Model/store/Board.hpp"
#include "EntityManager.hpp"
#include "Utils/LevelLoader.hpp"

namespace model {

class LevelManager {
 public:
  LevelManager(const std::string& levelsFile);

  // Load into given board and entity manager
  void loadLevelInto(std::size_t index, Board& board, model::EntityManager& entityManager);
  void loadNextInto(Board& board, model::EntityManager& entityManager);
  void restartCurrentInto(Board& board, model::EntityManager& entityManager);

  std::size_t getCurrentLevelIndex() const { return currentLevelIndex_; }
  bool hasNextLevel() const;

 private:
  std::string levelsFile_;
  std::size_t currentLevelIndex_;
};

}  // namespace model

#endif  // MODEL_LEVELMANAGER_HPP
