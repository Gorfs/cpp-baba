#ifndef LEVEL_LEVELLOADER_HPP
#define LEVEL_LEVELLOADER_HPP

#include <string>

#include "Model/Board.hpp"

namespace Utils {

class LevelLoader {
 public:
  static model::Board loadFromFile(const std::string& filepath);

 private:
  static model::Board loadFromJson(const std::string& jsonString);
};

}  // namespace Utils

#endif  // LEVEL_LEVELLOADER_HPP
