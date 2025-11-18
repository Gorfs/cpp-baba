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
    } else {
      throw std::runtime_error("Unknown entity type: " + typeStr);
    }

    model::Entity* entity = new model::Entity(x, y, type);

    // Ajout des composants en fonction du type d'entité
    if (type == constants::EntityType::BABA) {
      entity->addComponent(new model::YouComponent());
      entity->addComponent(new model::PushComponent());
    } else if (type == constants::EntityType::WALL) {
      entity->addComponent(new model::StopComponent());
    } else if (type == constants::EntityType::ROCK) {
      entity->addComponent(new model::PushComponent());
    } else if (type == constants::EntityType::FLAG) {
      // Flag typically has no special properties by default
    }

    board.addEntity(entity);
  }

  return board;
}

}  // namespace Utils
