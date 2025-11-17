#include "Utils/LevelLoader.hpp"

#include <fstream>
#include <nlohmann/json.hpp>

#include "Model/Board.hpp"
#include "Model/Components.hpp"
#include "Model/Entity.hpp"

using json = nlohmann::json;

namespace Utils {

model::Board LevelLoader::loadFromFile(const std::string& filepath) {
  std::ifstream file(filepath);
  if (!file.is_open()) {
    throw std::runtime_error("Cannot open level file: " + filepath);
  }

  json j;
  file >> j;

  return loadFromJson(j.dump());
}

model::Board LevelLoader::loadFromJson(const std::string& jsonString) {
  json j = json::parse(jsonString);

  int width = j["width"];
  int height = j["height"];

  model::Board board(width, height);

  for (const json& entityJson : j["entities"]) {
    int x = entityJson["x"];
    int y = entityJson["y"];

    std::string typeStr = entityJson["type"].get<std::string>();
    config::EntityType type;

    if (typeStr == "BABA") {
      type = config::EntityType::BABA;
    } else if (typeStr == "WALL") {
      type = config::EntityType::WALL;
    } else if (typeStr == "ROCK") {
      type = config::EntityType::ROCK;
    } else if (typeStr == "FLAG") {
      type = config::EntityType::FLAG;
    } else {
      throw std::runtime_error("Unknown entity type: " + typeStr);
    }

    model::Entity* entity = new model::Entity(x, y, type);

    if (type == config::EntityType::BABA) {
      entity->addComponent(new model::YouComponent());
      entity->addComponent(new model::PushComponent());
    } else if (type == config::EntityType::WALL) {
      entity->addComponent(new model::StopComponent());
    } else if (type == config::EntityType::ROCK) {
      entity->addComponent(new model::PushComponent());
    } else if (type == config::EntityType::FLAG) {
      // Flag typically has no special properties by default
    }

    board.addEntity(entity);
  }

  return board;
}

}  // namespace Utils
