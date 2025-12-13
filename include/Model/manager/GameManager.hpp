#ifndef MODEL_GAME_MANAGER_HPP
#define MODEL_GAME_MANAGER_HPP

#include <string>
#include <vector>

#include "Model/store/Board.hpp"
#include "EntityManager.hpp"
#include "Model/GameState.hpp"
#include "LevelManager.hpp"
#include "Model/UndoManager.hpp"
#include "Model/IGameObserver.hpp"
#include "Model/GameRenderData.hpp"
#include "Model/IGameObserver.hpp"
#include "Model/GameRenderData.hpp"

namespace model {

/**
 * @class GameManager
 * @brief Top-level game coordinator implementing the Observer pattern.
 *
 * GameManager orchestrates all game subsystems:
 * - Board (grid dimensions, win state)
 * - EntityManager (entity lifecycle, movement, rules)
 * - GameState (menu, playing, paused, quit)
 * - LevelManager (level loading/progression)
 * - UndoManager (move history for undo functionality)
 *
 * ## Responsibilities:
 * - Process player moves (via playerMove)
 * - Manage game state transitions (pause, unpause, quit)
 * - Load/restart levels
 * - Coordinate undo operations
 * - Notify observers of state changes (Observer pattern)
 * - Generate rendering data (DTO for View layer)
 *
 * ## Observer Pattern:
 * - Maintains list of IGameObserver* subscribers.
 * - Notifies on: player move, pause toggle, level load.
 * - Observers must register/unregister properly to avoid dangling pointers.
 *
 * ## Undo Mechanism:
 * - Saves EntityManager + Board snapshots before each successful move.
 * - Limited history (default 100 moves).
 * - Undo restores previous snapshot and triggers full update().
 *
 * ## Ownership:
 * - Owns Board, EntityManager, GameState, LevelManager, UndoManager (by value).
 * - Stores non-owning pointers to observers (callers manage lifetime).
 *
 * ## Threading:
 * - NOT thread-safe. All methods must be called from same thread.
 *
 * ## Performance:
 * - playerMove() includes snapshot save (deep copy of all entities).
 * - May be expensive with many entities; consider limiting undo history.
 */
class GameManager {
 public:
  /**
   * @brief Initializes GameManager with default board and loads first level.
   */
  GameManager();

  /**
   * @brief Processes a player move in the specified direction.
   * @param dir Direction to move (Left/Right/Up/Down).
   *
   * Execution flow:
   * 1. Attempt to move all entities with YOU property
   * 2. If any move succeeds, save undo snapshot
   * 3. Handle PULL mechanic if Ctrl modifier active
   * 4. Run full entity update (rules + interactions)
   * 5. Check win condition
   * 6. Notify observers
   *
   * @note Saves state ONLY if movement succeeds (performance optimization).
   * @note Expensive operation due to snapshot creation.
   */
  void playerMove(constants::Direction dir);

  /**
   * @brief Toggles between Playing and Paused states.
   * @note No effect if in Menu or Quit state.
   */
  void togglePause();

  /**
   * @brief Sets Ctrl modifier state (for PULL mechanic).
   * @param activated true if Ctrl is pressed.
   */
  void setCtrlModifier(bool activated);

  /**
   * @brief Returns all entities in the game.
   * @return Vector of non-owning Entity pointers.
   */
  std::vector<Entity*> getAllEntities() const;

  /**
   * @brief Returns board dimensions.
   * @return Pair of (width, height).
   */
  const std::pair<int, int> getBoardSize() const { return {board_.getWidth(), board_.getHeight()}; }

  /**
   * @brief Access to game state manager.
   */
  GameState& getGameState() { return gameState_; }
  const GameState& getGameState() const { return gameState_; }

  /**
   * @brief Returns whether the win condition is met.
   * @return true if any YOU entity is on a WIN entity.
   */
  bool getWinStatus() const { return board_.getWinStatus(); }

  /**
   * @brief Sets win status (used internally).
   */
  void setWinStatus(bool status) { board_.setWinStatus(status); }

  /**
   * @brief Returns Ctrl modifier state.
   */
  bool getCtrlModifier()const { return ctrlModifier_; }

  /**
   * @brief Loads a specific level by index.
   * @param idx Level index (0-based).
   * @throws std::out_of_range if index invalid.
   * @note Clears undo history.
   */
  void loadLevelAtIndex(std::size_t idx);

  /**
   * @brief Loads the next level in sequence.
   * @note Clears undo history.
   */
  void loadNextLevel();

  /**
   * @brief Returns current level index.
   */
  std::size_t getCurrentLevelIndex() const { return currentLevelIndex_; }

  /**
   * @brief Reverts to previous game state (undo last move).
   * @return true if undo succeeded, false if history empty.
   * @note Expensive: restores full entity snapshot.
   */
  bool undoLastMove();

  // ========== Observer Pattern ==========
  /**
   * @brief Registers an observer for game state notifications.
   * @param observer Non-owning pointer. Caller manages lifetime.
   * @warning Observer must call removeObserver() before destruction.
   */
  void addObserver(IGameObserver* observer);

  /**
   * @brief Unregisters an observer.
   * @param observer Pointer to remove from notification list.
   */
  void removeObserver(IGameObserver* observer);

  /**
   * @brief Generates rendering data (DTO for View layer).
   * @return GameRenderData containing entity positions and board size.
   * @note Decouples View from Model internals.
   */
  GameRenderData getRenderData() const;

 private:
  Board board_;                                      ///< Game grid (dimensions, win status)
  EntityManager entityManager_;                      ///< Entity lifecycle and movement
  GameState gameState_;                              ///< Current state (menu/playing/paused)
  UndoManager undoManager_{100};                     ///< Move history (100 move limit)
  model::LevelManager levelManager_{"levels/levels.json"};  ///< Level loading
  std::size_t currentLevelIndex_ = 0;                ///< Active level index
  bool ctrlModifier_ = false;                        ///< Ctrl key state (for PULL)
  std::vector<IGameObserver*> observers_;            ///< Registered observers (non-owning)

  /**
   * @brief Checks if player is on WIN tile and updates board state.
   */
  void updateWinCondition();

  /**
   * @brief Calls onGameStateChanged() on all registered observers.
   */
  void notifyObservers();
};

}  // namespace model

#endif  // MODEL_GAME_MANAGER_HPP
