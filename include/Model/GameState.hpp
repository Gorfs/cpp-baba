#ifndef MODEL_GAMESTATE_HPP
#define MODEL_GAMESTATE_HPP

#include "Utils/Constants.hpp"

namespace model {

class EntityManager;  // Forward declaration

/**
 * @class GameState
 * @brief Centralise tout l'état du jeu.
 *
 * GameState gère:
 * - L'état du flux de jeu (Menu/Playing/Paused/Quit)
 * - Le statut de victoire
 * - Le modificateur Ctrl (pour le mode PULL)
 * - L'index du niveau actuel
 *
 * ## State Transitions:
 * - Menu → Playing: User selects "Play" from menu
 * - Playing ←→ Paused: Toggle via pause input
 * - Any → Quit: User selects "Quit" or closes window
 *
 * ## Design:
 * - Centralise tout l'état pour éviter sa dispersion
 * - Simple et facile à comprendre
 */
class GameState {
 public:
  /**
   * @brief Initializes to Menu state.
   */
  GameState()
      : currentState_(constants::GameState::Menu),
        hasWon_(false),
        ctrlModifier_(false),
        currentLevelIndex_(0) {}

  // ===== État du flux de jeu =====

  /** @brief Returns current state enum value. */
  constants::GameState getCurrentState() const { return currentState_; }

  /** @brief Sets state directly. */
  void setState(constants::GameState state) { currentState_ = state; }

  /** @brief Checks if in Playing state. */
  bool isPlaying() const { return currentState_ == constants::GameState::Playing; }

  /** @brief Checks if in Paused state. */
  bool isPaused() const { return currentState_ == constants::GameState::Paused; }

  /** @brief Checks if in Menu state. */
  bool isMenu() const { return currentState_ == constants::GameState::Menu; }

  /** @brief Checks if in Quit state. */
  bool shouldQuit() const { return currentState_ == constants::GameState::Quit; }

  /** @brief Gets current state enum value. */
  constants::GameState getState() const { return currentState_; }

  /** @brief Toggles between Playing and Paused states. */
  void togglePause() {
    if (currentState_ == constants::GameState::Playing) {
      currentState_ = constants::GameState::Paused;
    } else if (currentState_ == constants::GameState::Paused) {
      currentState_ = constants::GameState::Playing;
    }
  }

  // ===== Statut de victoire =====

  /** @brief Returns whether the level is won. */
  bool hasWon() const { return hasWon_; }

  /** @brief Sets win status. */
  void setWinStatus(bool status) { hasWon_ = status; }

  /**
   * @brief Checks if any YOU entity is on a WIN entity.
   * @param entityManager For querying entities.
   * @return true if win condition met.
   */
  bool checkWinCondition(const EntityManager& entityManager);

  // ===== Modificateur Ctrl (mode PULL) =====

  /** @brief Returns Ctrl modifier state. */
  bool isCtrlPressed() const { return ctrlModifier_; }

  /** @brief Sets Ctrl modifier state. */
  void setCtrlModifier(bool pressed) { ctrlModifier_ = pressed; }

  // ===== Gestion du niveau =====

  /** @brief Returns current level index. */
  std::size_t getCurrentLevelIndex() const { return currentLevelIndex_; }

  /** @brief Sets current level index. */
  void setCurrentLevelIndex(std::size_t index) { currentLevelIndex_ = index; }

  /**
   * @brief Réinitialise l'état pour un nouveau niveau.
   */
  void resetForNewLevel() {
    hasWon_ = false;
    setState(constants::GameState::Playing);
  }

 private:
  constants::GameState currentState_;  ///< État du flux (Menu/Playing/Paused/Quit)
  bool hasWon_;                        ///< Le joueur a-t-il gagné ?
  bool ctrlModifier_;                  ///< Ctrl enfoncé (mode PULL)
  std::size_t currentLevelIndex_;      ///< Index du niveau actuel
};

}  // namespace model

#endif  // MODEL_GAMESTATE_HPP
