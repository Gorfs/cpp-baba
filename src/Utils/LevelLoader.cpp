#include "Utils/LevelLoader.hpp"

#include <fstream>
#include <nlohmann/json.hpp>

#include "Model/Board.hpp"
#include "Model/Entity.hpp"

using json = nlohmann::json;

namespace Utils {
  
bool shouldBePushable(constants::EntityType type) {
  switch (type) {
    case constants::EntityType::TEXT_IS:
    case constants::EntityType::TEXT_PUSH:
    case constants::EntityType::TEXT_WALL:
    case constants::EntityType::TEXT_STOP:
      return true;
    default:
      return false;
  }
}

model::Board LevelLoader::loadFromFile(const std::string& filepath) {
  std::ifstream file(filepath);
  if (!file.is_open()) {
    throw std::runtime_error("Cannot open level file: " + filepath);
  }

  json j;     // on crée un objet json
  file >> j;  // on lit le fichier dans l'objet json

  return loadFromJson(j.dump());  // on utilise dump pour convertir l'objet json en string
}

model::Board LevelLoader::loadFromJson(const std::string& jsonString) {
  json j = json::parse(jsonString);  // on le parse à partir de la string

  int width = j["width"];
  int height = j["height"];

  model::Board board(width, height);

  for (const json& entityJson : j["entities"]) {
    int x = entityJson["x"];
    int y = entityJson["y"];

    std::string typeStr = entityJson["type"].get<std::string>();  // Récupération du type en tant que string
    constants::EntityType type;

    // Mapping de la string au type d'entité
    if (typeStr == "BABA") {
      type = constants::EntityType::BABA;
    } else if (typeStr == "WALL") {
      type = constants::EntityType::WALL;
    } else if (typeStr == "ROCK") {
      type = constants::EntityType::ROCK;
    } else if (typeStr == "FLAG") {
      type = constants::EntityType::FLAG;
    } else if (typeStr == "TEXT_WALL") {
      type = constants::EntityType::TEXT_WALL;
    } else if (typeStr == "TEXT_STOP") {
      type = constants::EntityType::TEXT_STOP;
    } else if (typeStr == "TEXT_PUSH") {
      type = constants::EntityType::TEXT_PUSH;
    } else if (typeStr == "TEXT_IS") {
      type = constants::EntityType::TEXT_IS;
    }else if (typeStr == "TEXT_BABA") {
      type = constants::EntityType::TEXT_BABA;
    }else if (typeStr == "TEXT_YOU") {
      type = constants::EntityType::TEXT_YOU;
    } else {
      throw std::runtime_error("Unknown entity type: " + typeStr);
    }

    model::Entity* entity = new model::Entity(x, y, type);

    // Ajout des propriétés en fonction du type d'entité
    if (shouldBePushable(type)) {
      entity->addProperty(constants::PropertyType::PUSH);
    } 
    board.getEntityManager().addEntity(entity);
  }

  return board;
}

}  // namespace Utils
