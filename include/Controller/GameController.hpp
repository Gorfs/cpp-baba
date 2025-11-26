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

  // Charge un niveau par index depuis le fichier unique
  void loadLevel(const std::string& filepath, std::size_t idx = 0);

 private:
  std::vector<model::Entity*>
      controlled_;                // controlled entities (may be empty)
  model::Board& board_;           // reference to the game board
  model::GameState& game_state_;  // reference to the game state
};

}  // namespace controller

#endif  // CONTROLLER_GAMECONTROLLER_HPP
