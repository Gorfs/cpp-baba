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
 * @brief Orchestrates the game update cycle.
 *
 * GameManager is responsible for coordinating updates between
 * Board, EntityManager, and RuleManager. It acts as the central
 * orchestrator for the game loop, keeping these components decoupled.
 */
class GameManager {
 public:
  GameManager();
  /**
   * @brief Processes a player move in the specified direction.
   * @param dir The direction in which the player(s) should move.
   * @details comme on a une mis a jour que sur le deplacement des joueurs, cette methode fait genre de update()
   */
  void playerMove(constants::Direction dir);
  void togglePause();
  void setCtrlModifier(bool activated);
  std::vector<Entity*> getAllEntities() const;
  const std::pair<int, int> getBoardSize() const { return {board_.getWidth(), board_.getHeight()}; }
  GameState& getGameState() { return gameState_; }
  const GameState& getGameState() const { return gameState_; }
  bool getWinStatus() const { return board_.getWinStatus(); }
  void setWinStatus(bool status) { board_.setWinStatus(status); }
  bool getCtrlModifier()const { return ctrlModifier_; }

  void loadLevelAtIndex(std::size_t idx);
  void loadNextLevel();
  std::size_t getCurrentLevelIndex() const { return currentLevelIndex_; }
  bool undoLastMove();

  // Observer pattern
  void addObserver(IGameObserver* observer);
  void removeObserver(IGameObserver* observer);
  
  // Data for rendering (DTO)
  GameRenderData getRenderData() const;

 private:
  Board board_;
  EntityManager entityManager_;
  GameState gameState_;
  UndoManager undoManager_{100};
  model::LevelManager levelManager_{"levels/levels.json"};
  std::size_t currentLevelIndex_ = 0;
  bool ctrlModifier_ = false;
  std::vector<IGameObserver*> observers_;
  
  void updateWinCondition();
  void notifyObservers();
};

}  // namespace model

#endif  // MODEL_GAME_MANAGER_HPP
