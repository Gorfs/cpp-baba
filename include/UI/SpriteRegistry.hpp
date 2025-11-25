#ifndef UI_SPRITE_REGISTRY_HPP
#define UI_SPRITE_REGISTRY_HPP

#include <utility>
#include <vector>

#include "Utils/Constants.hpp"

namespace ui {

enum class TextureGroup {
  Characters,
  Tiled,
  Static,
  Text,
  objects
};

struct SpriteDefinition {
  constants::EntityType type;
  TextureGroup textureGroup;
  std::pair<int, int> spriteTopLeft;
};

const std::vector<SpriteDefinition>& getSpriteDefinitions();
const SpriteDefinition* findSpriteDefinition(constants::EntityType type);

}  // namespace ui

#endif  // UI_SPRITE_REGISTRY_HPP
