#ifndef UTILS_LEVELLOADER_HPP
#define UTILS_LEVELLOADER_HPP

#include <nlohmann/json.hpp>
#include <string>

#include "Model/Board.hpp"

namespace model {

class LevelLoader {
 public:
  // Charge le niveau à partir d'un chemin de fichier (publique)
  static model::Board loadFromFile(const std::string& filepath);

  // Charge le niveau à partir d'une chaîne JSON brute (publique, utile pour les tests)
  static model::Board loadFromJson(const std::string& jsonString);

  // Charge un niveau par index depuis un fichier contenant un tableau 'levels'
  static model::Board loadLevelFromFileByIndex(const std::string& filepath, std::size_t idx);

  // Charge un niveau par index depuis une chaîne JSON brute
  static model::Board loadLevelFromJsonByIndex(const std::string& jsonString, std::size_t idx);

 private:
  // Le cœur de la logique de chargement, prend l'objet JSON déjà parsé (privée)
  static model::Board loadFromJsonObject(const nlohmann::json& j);

  // Charge un niveau à partir d'un objet JSON contenant un tableau 'levels'
  static model::Board loadFromJsonLevelsArray(const nlohmann::json& j, std::size_t idx);

  // Fonctions d'aide pour séparer les niveaux d'abstraction
  static model::Board initializeBoard(const nlohmann::json& j);
  static void loadEntitiesIntoBoard(model::Board& board, const nlohmann::json& j);
  static constants::EntityType findEntityType(const std::string& typeStr);
};

}  // namespace model
#endif  // UTILS_LEVELLOADER_HPP
