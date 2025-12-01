#ifndef CONTROLLER_GAMECONTROLLER_HPP
#define CONTROLLER_GAMECONTROLLER_HPP

#include <vector>

#include "Model/Board.hpp"
#include "Model/Entity.hpp"
#include "Model/GameState.hpp"

namespace controller {

enum class Input { Left,
                   Right,
                   Up,
                   Down,
                   Pause,
                   Escape,
                   Restart,
                   Unknown };

class GameController {
 public:
  explicit GameController(model::Board& board, model::GameState& gameState)
      : board_(board), game_state_(gameState) {}

  // Set exactly one controlled entity (convenience for single-entity control)
  void setControlledEntity(model::Entity& entity) {
    clearControlledEntities();
    addControlledEntity(entity);
  }

  // Multi-entity control API
  void setControlledEntities(const std::vector<model::Entity*>& entities);
  void addControlledEntity(model::Entity& entity);
  void clearControlledEntities();

  void onInput(Input input);

  void loadLevel(const model::Board& board);

  void selectControlledEntities();

 private:
  std::vector<model::Entity*>
      controlled_;                // controlled entities (may be empty)
  model::Board& board_;           // reference to the game board
  model::GameState& game_state_;  // reference to the game state
};

}  // namespace controller

#endif  // CONTROLLER_GAMECONTROLLER_HPP
