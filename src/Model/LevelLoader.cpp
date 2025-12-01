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
  // 1. Initialisation du plateau
  if (!j.contains("width") || !j.contains("height")) {
    throw std::runtime_error("JSON is missing 'width' or 'height' fields.");
  }
  int width = j["width"];
  int height = j["height"];
  model::Board board(width, height);

  // 2. Préparation du registre d'entités (pour la recherche de type)
  const std::vector<model::ModelEntityDefinition>& registeredDefinitions =
      model::getModelEntityDefinitions();
  // On conserve ici la création de ce vecteur de pointeurs, assumant que c'est la structure
  // de votre EntityRegistry.
  std::vector<const model::ModelEntityDefinition*> definitionsByName;
  definitionsByName.reserve(registeredDefinitions.size());
  for (std::size_t i = 0; i < registeredDefinitions.size(); ++i) {
    definitionsByName.push_back(&registeredDefinitions[i]);
  }

  // 3. Parcours des entités dans le JSON
  if (!j.contains("entities") || !j["entities"].is_array()) {
    utils::log(utils::LogLevel::WARN, "JSON does not contain an 'entities' array.");
    return board;
  }

  for (const json& entityJson : j["entities"]) {
    // Vérification des champs requis
    if (!entityJson.contains("x") || !entityJson.contains("y") || !entityJson.contains("type")) {
      utils::log(utils::LogLevel::WARN, "Entity JSON is missing required fields.");
      continue;
    }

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
      utils::log(utils::LogLevel::WARN, ("Unknown entity type: " + typeStr).c_str());  // pour débug et c_str pour pouro la fin du char
      continue;
    }
    constants::EntityType type = matchedDefinition->type;

    // Création et ajout de l'entité
    model::Entity* entity = new model::Entity(x, y, type);
    board.getEntityManager().addEntity(entity);
  }

  // S'assurer que les règles initiales sont appliquées (ex: BABA IS YOU)
  board.getEntityManager().update();

  return board;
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
