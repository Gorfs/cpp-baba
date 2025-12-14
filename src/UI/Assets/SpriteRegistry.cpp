#include "UI/Assets/SpriteRegistry.hpp"

namespace ui {
namespace {

using DefinitionList = std::vector<SpriteDefinition>;

DefinitionList buildDefinitions() {
  return DefinitionList{
      {constants::EntityType::BABA, TextureGroup::Characters, {26, 1}, 2, true, true},
      {constants::EntityType::WALL, TextureGroup::Tiled, {476, 1501},1, false, true},
      {constants::EntityType::ROCK, TextureGroup::Static, {226, 601},1, false, true},
      {constants::EntityType::FLAG, TextureGroup::Static, {101, 226},1, false, true},
      {constants::EntityType::LAVA, TextureGroup::Tiled, {476, 2123},1, false, false}, // bizarement dans les assets la lave n'est pas animee
      {constants::EntityType::SKULL, TextureGroup::objects, {251, 997},1, false, true},
      {constants::EntityType::WATER, TextureGroup::Tiled, {476, 1576},1, false, true},
      {constants::EntityType::BUSH, TextureGroup::Tiled, {0, 0},1},

      {constants::EntityType::TEXT_IS, TextureGroup::Text, {226, 76},1, false, true},
      {constants::EntityType::TEXT_PUSH, TextureGroup::Text, {1, 301},1, false, true},
      {constants::EntityType::TEXT_PULL, TextureGroup::Text, {76, 301},1,false, true},
      {constants::EntityType::TEXT_STOP, TextureGroup::Text, {251, 2894},1,false, true},
      {constants::EntityType::TEXT_YOU, TextureGroup::Text, {226, 226},1,false, true},
      {constants::EntityType::TEXT_WIN, TextureGroup::Text, {276, 1123},1,false, true},
      {constants::EntityType::TEXT_DEFEAT, TextureGroup::Text, {51, 2650},1,false, true},
      {constants::EntityType::TEXT_SINK, TextureGroup::Text, {51, 805},1,false, true},
      {constants::EntityType::TEXT_HOT, TextureGroup::Text, {101, 730},1,false, true},
      {constants::EntityType::TEXT_MELT, TextureGroup::Text, {151, 730},1,false, true},
      {constants::EntityType::TEXT_OPEN, TextureGroup::Text, {226, 730},1, false, true},
      {constants::EntityType::TEXT_FLOAT, TextureGroup::Text, {226, 805},1, false, true},

      {constants::EntityType::TEXT_BABA, TextureGroup::Characters, {1, 1},1, false, true},
      {constants::EntityType::TEXT_WALL, TextureGroup::Tiled, {426, 1501},1,false, true},
      {constants::EntityType::TEXT_LAVA, TextureGroup::Tiled , {426, 2123},1, false, true},
      {constants::EntityType::TEXT_ROCK, TextureGroup::Static, {476, 1307},1, false, true},
      {constants::EntityType::TEXT_FLAG, TextureGroup::Static , {251, 1307},1, false, true},
      {constants::EntityType::TEXT_WATER, TextureGroup::Tiled, {451, 2348},1, false, true},
      {constants::EntityType::TEXT_SKULL, TextureGroup::objects, {151, 997},1, false, true},
      {constants::EntityType::TEXT_GRASS, TextureGroup::Text, {0, 0},1},
      {constants::EntityType::TEXT_LOCK, TextureGroup::Static , {751, 376},1, true, false},
      {constants::EntityType::TEXT_KEY, TextureGroup::Static, {76, 376},1, false, true},
      {constants::EntityType::GATE, TextureGroup::Static, {776, 376},1, false, true},
      {constants::EntityType::KEY, TextureGroup::Static, {101, 376},1, false, true},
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
