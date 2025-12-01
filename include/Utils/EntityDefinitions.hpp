#ifndef UTILS_ENTITY_DEFINITIONS_HPP
#define UTILS_ENTITY_DEFINITIONS_HPP

#include <string>
#include <utility>
#include <vector>

#include "Utils/Constants.hpp"

namespace utils {

// Logical grouping of texture atlases (kept view-agnostic: no SFML types).
enum class TextureGroup {
  Characters,
  Tiled,
  Static,
  Text,
  Object
};

struct EntityDefinition {
  constants::EntityType type;
  const char* jsonId;                  // identifier used in level JSON files
  TextureGroup textureGroup;           // which sprite sheet to sample from
  std::pair<int, int> spriteTopLeft;   // pixel coordinates within the sheet
};

const std::vector<EntityDefinition>& getEntityDefinitions();
const EntityDefinition* findDefinition(constants::EntityType type);
const EntityDefinition* findDefinitionByName(const std::string& name);

}  // namespace Utils

#endif  // UTILS_ENTITY_DEFINITIONS_HPP
