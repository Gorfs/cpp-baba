#include "UI/SpriteRegistry.hpp"

namespace ui {
namespace {

using DefinitionList = std::vector<SpriteDefinition>;

DefinitionList buildDefinitions() {
  return DefinitionList{
      {constants::EntityType::BABA, TextureGroup::Characters, {26, 1}},
      {constants::EntityType::WALL, TextureGroup::Tiled, {476, 1501}},
      {constants::EntityType::ROCK, TextureGroup::Tiled, {0, 0}},
      {constants::EntityType::FLAG, TextureGroup::Tiled, {101, 226}},
      {constants::EntityType::LAVA, TextureGroup::Tiled, {476, 2123}},
      {constants::EntityType::SKULL, TextureGroup::Tiled, {0, 0}},
      {constants::EntityType::WATER, TextureGroup::Tiled, {476, 1576}},
      {constants::EntityType::BUSH, TextureGroup::Tiled, {0, 0}},

      {constants::EntityType::TEXT_IS, TextureGroup::Text, {276, 76}},
      {constants::EntityType::TEXT_PUSH, TextureGroup::Text, {76, 2894}},
      {constants::EntityType::TEXT_STOP, TextureGroup::Text, {251, 2894}},
      {constants::EntityType::TEXT_YOU, TextureGroup::Text, {226, 226}},
      {constants::EntityType::TEXT_WIN, TextureGroup::Text, {0, 0}},
      {constants::EntityType::TEXT_DEFEAT, TextureGroup::Text, {0, 0}},
      {constants::EntityType::TEXT_SINK, TextureGroup::Text, {0, 0}},
      {constants::EntityType::TEXT_HOT, TextureGroup::Text, {0, 0}},
      {constants::EntityType::TEXT_MELT, TextureGroup::Text, {0, 0}},
      {constants::EntityType::TEXT_OPEN, TextureGroup::Text, {0, 0}},
      {constants::EntityType::TEXT_FLOAT, TextureGroup::Text, {0, 0}},

      {constants::EntityType::TEXT_BABA, TextureGroup::Characters, {1, 1}},
      {constants::EntityType::TEXT_WALL, TextureGroup::Tiled, {426, 1501}},
      {constants::EntityType::TEXT_LAVA, TextureGroup::Text, {0, 0}},
      {constants::EntityType::TEXT_ROCK, TextureGroup::Text, {0, 0}},
      {constants::EntityType::TEXT_FLAG, TextureGroup::Text, {0, 0}},
      {constants::EntityType::TEXT_WATER, TextureGroup::Text, {0, 0}},
      {constants::EntityType::TEXT_SKULL, TextureGroup::Text, {0, 0}},
      {constants::EntityType::TEXT_GRASS, TextureGroup::Text, {0, 0}},
  };
}

const DefinitionList& definitions() {
  static const DefinitionList defs = buildDefinitions();
  return defs;
}

}  // namespace

const std::vector<SpriteDefinition>& getSpriteDefinitions() { return definitions(); }

const SpriteDefinition* findSpriteDefinition(constants::EntityType type) {
  for (const ui::SpriteDefinition& def : definitions()) {
    if (def.type == type) return &def;
  }
  return nullptr;
}

}  // namespace ui
