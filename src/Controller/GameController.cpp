#include "Controller/GameController.hpp"

#include "Model/Board.hpp"
#include "Model/Entity.hpp"
#include "Model/Position.hpp"
#include "Utils/Helpers.hpp"

namespace controller {

void GameController::setControlledEntities(
    const std::vector<model::Entity*>& entities) {
  controlled_.clear();
  for (size_t i = 0; i < entities.size(); ++i) {
    model::Entity* e = entities[i];
    if (e != nullptr) {
      controlled_.push_back(e);
    }
  }
}

void GameController::addControlledEntity(model::Entity& entity) {
  controlled_.push_back(&entity);
}

void GameController::clearControlledEntities() { controlled_.clear(); }

void GameController::onInput(Input input) {
  if (input == Input::Escape || input == Input::Pause) {
    game_state_.togglePause();  // Délègue au Model
    return;
  }

  if (!game_state_.isPlaying()) {
    return;
  }

  constants::Direction dir;
  switch (input) {
    case Input::Left:
      dir = constants::Direction::Left;
      break;
    case Input::Right:
      dir = constants::Direction::Right;
      break;
    case Input::Up:
      dir = constants::Direction::Up;
      break;
    case Input::Down:
      dir = constants::Direction::Down;
      break;
    default:
      return;
  }

  const std::vector<model::Entity*>& players = board_.getEntityManager().getPlayers();
  board_.moveEntities(players, dir);
}

void GameController::loadLevel(const model::Board& board) {
  board_ = board;
}

void GameController::selectControlledEntities() {
  clearControlledEntities();
  const std::vector<model::Entity*>& players = board_.getEntityManager().getPlayers();
  setControlledEntities(players);
}

}  // namespace controller
