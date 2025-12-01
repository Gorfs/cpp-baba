#include "Model/LevelLoader.hpp"

#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <vector>

#include "Model/Board.hpp"
#include "Model/Entity.hpp"
#include "Model/EntityRegistry.hpp"
#include "Utils/Constants.hpp"
#include "Utils/Logger.hpp"

using json = nlohmann::json;

namespace model {

// --- Fonctions publiques ---

model::Board LevelLoader::loadFromFile(const std::string& filepath) {
  std::ifstream file(filepath);
  if (!file.is_open()) {
    throw std::runtime_error("Cannot open level file: " + filepath);
  }

  json j;
  // Lecture directe du fichier dans l'objet JSON
  file >> j;

  // Appel à la fonction interne pour le traitement, évitant j.dump()
  // Si le fichier contient un tableau 'levels', charger le premier niveau par défaut
  if (j.contains("levels") && j["levels"].is_array()) {
    return loadFromJsonLevelsArray(j, 0);
  }
  return loadFromJsonObject(j);
}

model::Board LevelLoader::loadFromJson(const std::string& jsonString) {
  // Garde cette fonction pour l'initialisation à partir de chaînes de caractères (tests, etc.)
  json j = json::parse(jsonString);
  if (j.contains("levels") && j["levels"].is_array()) {
    return loadFromJsonLevelsArray(j, 0);
  }
  return loadFromJsonObject(j);
}

model::Board LevelLoader::loadLevelFromFileByIndex(const std::string& filepath, std::size_t idx) {
  std::ifstream file(filepath);
  if (!file.is_open()) {
    throw std::runtime_error("Cannot open level file: " + filepath);
  }
  json j;
  file >> j;
  return loadFromJsonLevelsArray(j, idx);
}

model::Board LevelLoader::loadLevelFromJsonByIndex(const std::string& jsonString, std::size_t idx) {
  json j = json::parse(jsonString);
  return loadFromJsonLevelsArray(j, idx);
}

// --- Fonction privée de logique de base ---

model::Board LevelLoader::loadFromJsonObject(const json& j) {
  // 1. Initialise le plateau et valide ses dimensions
  model::Board board = initializeBoard(j);

  // 2. Charge toutes les entités du JSON dans le plateau
  loadEntitiesIntoBoard(board, j);

  // 3. Applique la logique de jeu initiale (ex: règles BABA IS YOU)
  board.getEntityManager().update();

  return board;
}

// --- Fonctions privées d'aide ---

model::Board LevelLoader::initializeBoard(const json& j) {
  if (!j.contains("width") || !j.contains("height")) {
    throw std::runtime_error("JSON is missing 'width' or 'height' fields.");
  }
  int width = j["width"];
  int height = j["height"];
  return model::Board(width, height);
}

void LevelLoader::loadEntitiesIntoBoard(model::Board& board, const json& j) {
  if (!j.contains("entities") || !j["entities"].is_array()) {
    utils::log(utils::LogLevel::WARN, "JSON does not contain an 'entities' array.");
    return;
  }

  const json::array_t& entitiesArray = j["entities"];
  for (json::array_t::const_iterator it = entitiesArray.begin();
       it != entitiesArray.end(); ++it) {
    const json& entityJson = *it;

    if (!entityJson.contains("x") || !entityJson.contains("y") || !entityJson.contains("type")) {
      utils::log(utils::LogLevel::WARN, "Entity JSON is missing required fields.");
      continue;
    }

    int x = entityJson["x"];
    int y = entityJson["y"];
    std::string typeStr = entityJson["type"].get<std::string>();

    constants::EntityType type = findEntityType(typeStr);
    if (type == constants::EntityType::ENTITY_NONE) {
      utils::log(utils::LogLevel::WARN, ("Unknown entity type: " + typeStr).c_str());
      continue;
    }

    model::Entity* entity = new model::Entity(x, y, type);
    board.getEntityManager().addEntity(entity);
  }
}

constants::EntityType LevelLoader::findEntityType(const std::string& typeStr) {
  const std::vector<model::ModelEntityDefinition>& definitions =
      model::getModelEntityDefinitions();

  for (std::size_t i = 0; i < definitions.size(); ++i) {
    if (typeStr == definitions[i].jsonId) {
      return definitions[i].type;
    }
  }

  return constants::EntityType::ENTITY_NONE;
}

model::Board LevelLoader::loadFromJsonLevelsArray(const json& j, std::size_t idx) {
  if (!j.contains("levels") || !j["levels"].is_array()) {
    throw std::runtime_error("JSON does not contain a 'levels' array.");
  }
  const auto& levels = j["levels"];
  if (idx >= levels.size()) {
    throw std::runtime_error("Level index out of bounds.");
  }
  return loadFromJsonObject(levels[idx]);
}
}  // namespace model
