#ifndef MODEL_GAME_MANAGER_HPP
#define MODEL_GAME_MANAGER_HPP

#include <string>
#include <vector>

#include "Model/store/Board.hpp"
#include "EntityManager.hpp"
#include "Model/GameState.hpp"
#include "LevelManager.hpp"
#include "Model/manager/UndoManager.hpp"
#include "Model/systems/MoveHandler.hpp"
#include "Model/IGameObserver.hpp"
#include "Model/GameRenderData.hpp"

namespace model {

/**
 * @class GameManager
 * @brief Coordinateur principal du jeu (façade).
 *
 * GameManager orchestre les sous-systèmes mais délègue les responsabilités:
 * - GameState: tout l'état du jeu (pause, victoire, niveau, ctrl)
 * - MoveHandler: logique de mouvement des joueurs
 * - EntityManager: gestion des entités
 * - LevelManager: chargement des niveaux
 * - UndoManager: historique pour undo
 *
 * ## Observer Pattern:
 * - Notifie les observers quand l'état change
 */
class GameManager {
 public:
  /**
   * @brief Initializes GameManager and loads first level.
   */
  GameManager();

  // Rule of Three: Disable copying (owns complex state)
  GameManager(const GameManager&) = delete;
  GameManager& operator=(const GameManager&) = delete;

  // Allow move semantics (optional, for future use)
  GameManager(GameManager&&) = default;
  GameManager& operator=(GameManager&&) = default;

  /**
   * @brief Processes a player move in the specified direction.
   * @param dir Direction to move (Left/Right/Up/Down).
   */
  void playerMove(constants::Direction dir);

  /** @brief Toggles between Playing and Paused states. */
  void togglePause();

  /** @brief Sets Ctrl modifier state (for PULL mechanic). */
  void setCtrlModifier(bool activated);

  /** @brief Returns all entities in the game. */
  std::vector<Entity*> getAllEntities() const;

  /** @brief Returns board dimensions. */
  const std::pair<int, int> getBoardSize() const {
    return {board_.getWidth(), board_.getHeight()};
  }

  // ===== Méthodes déléguées pour éviter violations Law of Demeter =====

  /** @brief Checks if in Playing state. */
  bool isPlaying() const { return gameState_.isPlaying(); }

  /** @brief Checks if in Paused state. */
  bool isPaused() const { return gameState_.isPaused(); }

  /** @brief Checks if in Menu state. */
  bool isMenu() const { return gameState_.isMenu(); }

  /** @brief Checks if should quit. */
  bool shouldQuit() const { return gameState_.shouldQuit(); }

  /** @brief Gets current game state. */
  constants::GameState getState() const { return gameState_.getState(); }

  /** @brief Sets game state. */
  void setState(constants::GameState state) {
    gameState_.setState(state);
    notifyObservers();
  }

  /** @brief Access to game state (read-only). */
  const GameState& getGameState() const { return gameState_; }

  /** @brief Returns whether the win condition is met. */
  bool getWinStatus() const { return gameState_.hasWon(); }

  /** @brief Resets win status. */
  void resetWinStatus() { gameState_.setWinStatus(false); }

  /** @brief Returns Ctrl modifier state. */
  bool getCtrlModifier() const { return gameState_.isCtrlPressed(); }

  /** @brief Updates win condition based on current state. */
  void updateWinCondition();

  /** @brief Returns whether background is enabled. */
  bool isBackgroundEnabled() const { return isBackgroundEnabled_; }

  /** @brief Sets background enabled state. */
  void setBackgroundEnabled(bool enabled) {
    isBackgroundEnabled_ = enabled;
    notifyObservers();
  }

  // ===== Gestion des niveaux =====

  /**
   * @brief Loads level at specific index.
   * @param idx Index of the level to load.
   */
  void loadLevelAtIndex(std::size_t idx);

  /** @brief Loads the next level in sequence. */
  void loadNextLevel();

  /** @brief Returns current level index. */
  std::size_t getCurrentLevelIndex() const {
    return gameState_.getCurrentLevelIndex();
  }

  /** @brief Reverts to previous game state (undo last move). */
  bool undoLastMove();

  // ===== Observer Pattern =====
  void addObserver(IGameObserver* observer);
  void removeObserver(IGameObserver* observer);

  /** @brief Generates rendering data (DTO for View layer). */
  GameRenderData getRenderData() const;

 private:
  void notifyObservers();

  // === Composants du jeu ===
  Board board_;                    ///< Grille de jeu
  EntityManager entityManager_;    ///< Gestion des entités
  GameState gameState_;            ///< État centralisé du jeu
  UndoManager undoManager_;        ///< Historique pour undo
  LevelManager levelManager_;      ///< Chargement des niveaux
  MoveHandler moveHandler_;
  std::vector<IGameObserver*> observers_;
  bool isBackgroundEnabled_;
};

}  // namespace model

#endif  // MODEL_GAME_MANAGER_HPP
