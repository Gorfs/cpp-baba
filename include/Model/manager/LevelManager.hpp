#ifndef MODEL_LEVELMANAGER_HPP
#define MODEL_LEVELMANAGER_HPP

#include <string>

#include "Model/store/Board.hpp"
#include "EntityManager.hpp"
#include "Utils/LevelLoader.hpp"

namespace model {

/**
 * @class LevelManager
 * @brief Manages level progression and loading from a levels file.
 *
 * LevelManager reads a JSON file containing multiple levels and provides
 * methods to load specific levels into provided Board and EntityManager instances.
 *
 * ## Responsibilities:
 * - Parse multi-level JSON file
 * - Extract individual level data by index
 * - Delegate to Utils::LevelLoader for actual entity creation
 * - Track current level index for progression
 *
 * ## Ownership:
 * - Does NOT own Board or EntityManager (accepts references).
 * - Owns the levels file path (string).
 *
 * ## JSON Format Expected:
 * @code{.json}
 * {
 *   "levels": [
 *     {
 *       "name": "Level 1",
 *       "width": 20,
 *       "height": 15,
 *       "entities": [{"type": "BABA", "x": 2, "y": 7}, ...]
 *     },
 *     ...
 *   ]
 * }
 * @endcode
 *
 * ## Side Effects:
 * - loadLevelInto() **clears** the EntityManager before loading.
 * - All existing Entity* pointers become invalid after load.
 *
 * ## Error Handling:
 * - Throws std::runtime_error if file cannot be opened.
 * - Throws std::out_of_range if level index invalid.
 */
class LevelManager {
 public:
  /**
   * @brief Constructs a LevelManager for the specified levels file.
   * @param levelsFile Path to JSON file containing level data.
   */
  LevelManager(const std::string& levelsFile);

  /**
   * @brief Loads a specific level into provided board and entity manager.
   * @param index Level index (0-based).
   * @param board Board to configure (dimensions will be set).
   * @param entityManager EntityManager to populate (will be cleared first).
   * @throws std::runtime_error if file not found or invalid format.
   * @throws std::out_of_range if index >= number of levels.
   * @warning Clears entityManager - invalidates all existing Entity* pointers.
   */
  void loadLevelInto(std::size_t index, Board& board, model::EntityManager& entityManager);

  /**
   * @brief Loads the next level (current + 1).
   * @param board Board to configure.
   * @param entityManager EntityManager to populate (cleared first).
   */
  void loadNextInto(Board& board, model::EntityManager& entityManager);

  /**
   * @brief Reloads the current level (for restart).
   * @param board Board to configure.
   * @param entityManager EntityManager to populate (cleared first).
   */
  void restartCurrentInto(Board& board, model::EntityManager& entityManager);

  /**
   * @brief Returns the currently active level index.
   */
  std::size_t getCurrentLevelIndex() const { return currentLevelIndex_; }

  /**
   * @brief Checks if there is a next level available.
   * @return true if currentIndex + 1 < total levels.
   */
  bool hasNextLevel() const;

  /**
   * @brief Returns the total number of levels in the file.
   * @return Number of levels, or 0 if file cannot be read.
   */
  std::size_t getTotalLevelCount() const;

 private:
  std::string levelsFile_;         ///< Path to JSON levels file
  std::size_t currentLevelIndex_;  ///< Currently active level (0-based)
};

}  // namespace model

#endif  // MODEL_LEVELMANAGER_HPP
