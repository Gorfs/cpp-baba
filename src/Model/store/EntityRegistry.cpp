#include "Model/store/EntityRegistry.hpp"
#include "include/Model/store/EntityRegistry.hpp"

namespace model {
namespace {

using DefinitionList = std::vector<ModelEntityDefinition>;

DefinitionList buildDefinitions() {
  return DefinitionList{
      {constants::EntityType::BABA, "BABA"},
      {constants::EntityType::WALL, "WALL"},
      {constants::EntityType::ROCK, "ROCK"},
      {constants::EntityType::FLAG, "FLAG"},
      {constants::EntityType::LAVA, "LAVA"},
      {constants::EntityType::SKULL, "SKULL"},
      {constants::EntityType::WATER, "WATER"},
      {constants::EntityType::BUSH, "GRASS"},
      {constants::EntityType::TEXT_BABA, "TEXT_BABA"},
      {constants::EntityType::TEXT_WALL, "TEXT_WALL"},
      {constants::EntityType::TEXT_LAVA, "TEXT_LAVA"},
      {constants::EntityType::TEXT_ROCK, "TEXT_ROCK"},
      {constants::EntityType::TEXT_FLAG, "TEXT_FLAG"},
      {constants::EntityType::TEXT_WATER, "TEXT_WATER"},
      {constants::EntityType::TEXT_SKULL, "TEXT_SKULL"},
      {constants::EntityType::TEXT_GRASS, "TEXT_GRASS"},
      {constants::EntityType::TEXT_IS, "TEXT_IS"},
      {constants::EntityType::TEXT_YOU, "TEXT_YOU"},
      {constants::EntityType::TEXT_WIN, "TEXT_WIN"},
      {constants::EntityType::TEXT_PUSH, "TEXT_PUSH"},
      {constants::EntityType::TEXT_PULL, "TEXT_PULL"},
      {constants::EntityType::TEXT_STOP, "TEXT_STOP"},
      {constants::EntityType::TEXT_HOT, "TEXT_HOT"},
      {constants::EntityType::TEXT_MELT, "TEXT_MELT"},
      {constants::EntityType::TEXT_SINK, "TEXT_SINK"},
      {constants::EntityType::TEXT_OPEN, "TEXT_OPEN"},
      {constants::EntityType::TEXT_FLOAT, "TEXT_FLOAT"},
      {constants::EntityType::TEXT_DEFEAT, "TEXT_DEFEAT"},
      {constants::EntityType::TEXT_OPEN, "TEXT_OPEN"},
      {constants::EntityType::TEXT_LOCK, "TEXT_LOCK"},
      {constants::EntityType::TEXT_KEY, "TEXT_KEY"},
      {constants::EntityType::KEY, "KEY"},
      {constants::EntityType::GATE, "GATE"},
  };
}

const DefinitionList& definitions() {
  static const DefinitionList defs = buildDefinitions();
  return defs;
}

}  // namespace

const std::vector<ModelEntityDefinition>& getModelEntityDefinitions() {
  return definitions();
}

const ModelEntityDefinition* findModelDefinitionByName(const std::string& name) {
  for (const ModelEntityDefinition& def : definitions()) {
    if (name == def.jsonId) return &def;
  }
  return nullptr;
}

}  // namespace model
