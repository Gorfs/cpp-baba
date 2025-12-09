#ifndef LEVEL_LEVELLOADER_HPP
#define LEVEL_LEVELLOADER_HPP

#include <string>

#include "../Model/store/Board.hpp"
#include "../Model/manager/EntityManager.hpp"

namespace utils {

class LevelLoader {
 public:
  static void loadFromFile(const std::string& filepath, model::Board& board, model::EntityManager& entityManager);

  // Load a single level from a JSON string (the JSON for one level).
  // This is public so callers (e.g., LevelManager) can extract one level
  // from a larger levels file and ask the loader to populate board/entityManager.
  static void loadFromJson(const std::string& jsonString, model::Board& board, model::EntityManager& entityManager);
};

}  // namespace Utils

#endif  // LEVEL_LEVELLOADER_HPP
