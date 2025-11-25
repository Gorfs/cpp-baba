#ifndef UTILS_LEVELLOADER_HPP
#define UTILS_LEVELLOADER_HPP

#include <nlohmann/json.hpp>
#include <string>

#include "Model/Board.hpp"

namespace utils {

class LevelLoader {
 public:
  // Charge le niveau à partir d'un chemin de fichier (publique)
  static model::Board loadFromFile(const std::string& filepath);

  // Charge le niveau à partir d'une chaîne JSON brute (publique, utile pour les tests)
  static model::Board loadFromJson(const std::string& jsonString);

 private:
  // Le cœur de la logique de chargement, prend l'objet JSON déjà parsé (privée)
  static model::Board loadFromJsonObject(const nlohmann::json& j);
};

}  // namespace utils
#endif  // UTILS_LEVELLOADER_HPP
