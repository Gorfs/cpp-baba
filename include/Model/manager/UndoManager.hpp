#ifndef MODEL_UNDOMANAGER_HPP
#define MODEL_UNDOMANAGER_HPP

#include <vector>

#include "Model/store/Board.hpp"
#include "EntityManager.hpp"
#include "Utils/Constants.hpp"

namespace model {

/**
 * @struct GameSnapshot
 * @brief Complete game state snapshot for undo functionality.
 *
 * Captures all information needed to restore a previous game state:
 * - All entity types, positions, and properties
 * - Board dimensions
 *
 * ## Memory:
 * - Lightweight per entity: ~40 bytes (type, position, properties vector)
 * - Total size depends on entity count (typically 20-100 entities per level)
 * - Example: 50 entities × 40 bytes = ~2KB per snapshot
 */
struct GameSnapshot {
  /**
   * @struct EntityData
   * @brief Serializable entity state (no pointers).
   */
  struct EntityData {
    constants::EntityType type;                        ///< Entity type
    Position position;                                 ///< Grid position
    std::vector<constants::PropertyType> properties;   ///< Active properties
  };

  std::vector<EntityData> entities;  ///< All entity states
  int boardWidth;                    ///< Board width at snapshot time
  int boardHeight;                   ///< Board height at snapshot time
};

/**
 * @class UndoManager
 * @brief Manages move history for undo/redo functionality.
 *
 * UndoManager implements the Memento pattern, storing complete game state
 * snapshots to enable reverting to previous states.
 *
 * ## Features:
 * - Saves full game state before each move
 * - Limited history (configurable, default 100 moves)
 * - Oldest snapshots discarded when limit reached (FIFO)
 *
 * ## Memory Management:
 * - Stores snapshots by value (deep copy of all entity data)
 * - No raw pointers (serializable format)
 * - Memory usage: ~2KB per snapshot × history limit
 *   (100 move limit ≈ 200KB)
 *
 * ## Performance:
 * - saveState(): O(n) where n = entity count (deep copy)
 * - undo(): O(n) for entity recreation + EntityManager::update()
 * - Expensive for large entity counts; consider limiting history
 *
 * ## Usage:
 * @code
 * UndoManager undo(50);  // 50 move history
 * undo.saveState(entityManager, board);  // Before move
 * // ... player move ...
 * if (mistake) {
 *   undo.undo(entityManager, board);  // Revert
 * }
 * @endcode
 */
class UndoManager {
 public:
  UndoManager(size_t maxHistory = 100) : maxHistory_(maxHistory) {}

  // Rule of Three: Explicitly allow default copy (all members are copyable)
  UndoManager(const UndoManager&) = default;
  UndoManager& operator=(const UndoManager&) = default;
  ~UndoManager() = default;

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
  std::vector<GameSnapshot> history_;  ///< Stored snapshots (FIFO when full)
  size_t maxHistory_;                  ///< Maximum snapshots to keep
};

}  // namespace model

#endif  // MODEL_UNDOMANAGER_HPP
