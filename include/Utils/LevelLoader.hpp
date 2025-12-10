#ifndef LEVEL_LEVELLOADER_HPP
#define LEVEL_LEVELLOADER_HPP

#include <string>

#include "Model/store/Board.hpp"
#include "Model/manager/EntityManager.hpp"

namespace utils {

/**
 * @class LevelLoader
 * @brief Static utility for loading level data from JSON into game objects.
 *
 * LevelLoader handles:
 * - Parsing JSON level definitions
 * - Creating Entity objects from JSON data
 * - Configuring Board dimensions
 * - Populating EntityManager with loaded entities
 *
 * ## JSON Format:
 * @code{.json}
 * {
 *   "width": 20,
 *   "height": 15,
 *   "entities": [
 *     {"type": "BABA", "x": 2, "y": 7},
 *     {"type": "TEXT_WALL", "x": 5, "y": 3},
 *     ...
 *   ]
 * }
 * @endcode
 *
 * ## Loading Process:
 * 1. Parse JSON (file or string)
 * 2. Extract width/height, configure board
 * 3. Iterate entities array
 * 4. Lookup entity type via EntityRegistry
 * 5. Create Entity objects
 * 6. Add to EntityManager
 * 7. Run initial update (apply rules)
 *
 * ## Side Effects:
 * - **Clears EntityManager** before loading (destroys existing entities)
 * - **Calls EntityManager::update()** to apply initial rules
 *
 * ## Error Handling:
 * - Throws std::runtime_error for file I/O errors
 * - Logs warnings for unknown entity types (continues loading)
 *
 * ## Usage:
 * @code
 * Board board(1, 1);
 * EntityManager em(board);
 * LevelLoader::loadFromFile("levels/level1.json", board, em);
 * // board and em now populated with level data
 * @endcode
 */
class LevelLoader {
 public:
  /**
   * @brief Loads level from JSON file into provided board and entity manager.
   * @param filepath Path to JSON file.
   * @param board Board to configure (dimensions updated).
   * @param entityManager EntityManager to populate (cleared first).
   * @throws std::runtime_error if file cannot be opened.
   * @warning Clears entityManager before loading.
   */
  static void loadFromFile(const std::string& filepath, model::Board& board, model::EntityManager& entityManager);

  /**
   * @brief Loads level from JSON string.
   * @param jsonString JSON level data as string.
   * @param board Board to configure.
   * @param entityManager EntityManager to populate (cleared first).
   * @note Useful for testing or loading from embedded data.
   */
  static void loadFromJson(const std::string& jsonString, model::Board& board, model::EntityManager& entityManager);
};

}  // namespace Utils

#endif  // LEVEL_LEVELLOADER_HPP
