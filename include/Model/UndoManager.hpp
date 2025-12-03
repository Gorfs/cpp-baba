#ifndef MODEL_UNDOMANAGER_HPP
#define MODEL_UNDOMANAGER_HPP

#include <vector>

#include "Model/Board.hpp"
#include "Model/EntityManager.hpp"
#include "Utils/Constants.hpp"

namespace model {

/**
 * @struct GameSnapshot
 * @brief Captures the complete state of the game at a moment in time.
 */
struct GameSnapshot {
  struct EntityData {
    constants::EntityType type;
    Position position;
    std::vector<constants::PropertyType> properties;
  };

  std::vector<EntityData> entities;
  int boardWidth;
  int boardHeight;
  bool winStatus;
};

/**
 * @class UndoManager
 * @brief Manages a history of game states to enable undo functionality.
 */
class UndoManager {
 public:
  UndoManager(size_t maxHistory = 100) : maxHistory_(maxHistory) {}

  /**
   * @brief Saves the current state of the game.
   * @param em The entity manager to capture.
   * @param board The board to capture.
   */
  void saveState(const EntityManager& em, const Board& board);

  /**
   * @brief Restores the last saved state.
   * @param em The entity manager to restore into.
   * @param board The board to restore into.
   * @return true if undo was successful, false if no history available.
   */
  bool undo(EntityManager& em, Board& board);

  /**
   * @brief Clears all saved history.
   */
  void clear() { history_.clear(); }

  /**
   * @brief Checks if undo is available.
   * @return true if there is at least one state in history.
   */
  bool canUndo() const { return !history_.empty(); }

 private:
  std::vector<GameSnapshot> history_;
  size_t maxHistory_;
};

}  // namespace model

#endif  // MODEL_UNDOMANAGER_HPP
