#include "Utils/LevelLoader.hpp"

#include <fstream>
#include <iostream>
#include <vector>
#include <nlohmann/json.hpp>

#include "../../include/Model/store/Board.hpp"
#include "../../include/Model/store/Entity.hpp"
#include "Model/store/EntityRegistry.hpp"

using json = nlohmann::json;

namespace utils {

void LevelLoader::loadFromFile(const std::string& filepath, model::Board& board, model::EntityManager& entityManager) {
  std::ifstream file(filepath);
  if (!file.is_open()) {
    throw std::runtime_error("Cannot open level file: " + filepath);
  }

  json j;     // on crée un objet json
  file >> j;  // on lit le fichier dans l'objet json

  loadFromJson(j.dump(), board, entityManager);  // on utilise dump pour convertir l'objet json en string
}

void LevelLoader::loadFromJson(const std::string& jsonString, model::Board& board, model::EntityManager& entityManager) {
  json j = json::parse(jsonString);  // on le parse à partir de la string

  int width = j["width"];
  int height = j["height"];

  board.setDimensions(width, height);

  const std::vector<model::ModelEntityDefinition>& registeredDefinitions =
      model::getModelEntityDefinitions();
  std::vector<const model::ModelEntityDefinition*> definitionsByName;
  definitionsByName.reserve(registeredDefinitions.size());
  for (std::size_t i = 0; i < registeredDefinitions.size(); ++i) {
    definitionsByName.push_back(&registeredDefinitions[i]);
  }

  for (const json& entityJson : j["entities"]) {
    int x = entityJson["x"];
    int y = entityJson["y"];

    std::string typeStr = entityJson["type"].get<std::string>();
    const model::ModelEntityDefinition* matchedDefinition = nullptr;
    for (std::size_t i = 0; i < definitionsByName.size(); ++i) {
      if (typeStr == definitionsByName[i]->jsonId) {
        matchedDefinition = definitionsByName[i];
        break;
      }
    }
    if (matchedDefinition == nullptr) {
      std::cerr << "Warning: Unknown entity type in JSON: " << typeStr << std::endl;
      continue;
    }
    constants::EntityType type = matchedDefinition->type;

    model::Entity* entity = new model::Entity(x, y, type);

    entityManager.addEntity(entity);
  }

  // Ensure initial rules are applied (e.g., BABA IS YOU) before the board is used.
  entityManager.update();
}

}  // namespace Utils
