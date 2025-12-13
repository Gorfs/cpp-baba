#ifndef MODEL_MOVEHANDLER_HPP
#define MODEL_MOVEHANDLER_HPP

#include "Utils/Constants.hpp"
#include "Model/manager/EntityManager.hpp"

namespace model {

/**
 * @class MoveHandler
 * @brief Gère la logique de mouvement des joueurs.
 *
 * Extrait la logique de mouvement de GameManager pour
 * respecter le principe de responsabilité unique (SRP).
 *
 * ## Responsabilités:
 * - Exécuter les mouvements des entités YOU
 * - Gérer le mode PUSH (normal) et PULL (avec Ctrl)
 * - Vérifier si un mouvement est possible
 */
class MoveHandler {
 public:
  /**
   * @brief Exécute un mouvement pour tous les joueurs.
   * @param entityManager Référence vers le gestionnaire d'entités.
   * @param dir Direction du mouvement.
   * @param pullMode true si le mode PULL est activé (Ctrl enfoncé).
   * @return true si au moins un mouvement a été effectué.
   */
  bool executeMove(EntityManager& entityManager,
                   constants::Direction dir,
                   bool pullMode);

  /**
   * @brief Vérifie si un mouvement est possible.
   * @param entityManager Référence vers le gestionnaire d'entités.
   * @param dir Direction du mouvement.
   * @return true si au moins un joueur peut bouger.
   */
  bool canMove(const EntityManager& entityManager, constants::Direction dir) const;
};

}  // namespace model

#endif  // MODEL_MOVEHANDLER_HPP
