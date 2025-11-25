#include "Controller/GameController.hpp"

#include <SFML/Window/Keyboard.hpp>

#include "Model/Board.hpp"
#include "Model/Entity.hpp"
#include "Model/Position.hpp"
#include "Utils/Helpers.hpp"
#include "Utils/LevelLoader.hpp"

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

void GameController::onKey(int keyCode) {
  using sf::Keyboard;

  if (keyCode == Keyboard::Escape || keyCode == Keyboard::P) {
    game_state_.togglePause();  // Délègue au Model
    return;
  }

  if (!game_state_.isPlaying()) {
    return;
  }

  constants::Direction dir;

  switch (keyCode) {
    case Keyboard::Left:
      dir = constants::Direction::Left;
      break;
    case Keyboard::Right:
      dir = constants::Direction::Right;
      break;
    case Keyboard::Up:
      dir = constants::Direction::Up;
      break;
    case Keyboard::Down:
      dir = constants::Direction::Down;
      break;
    default:
      return;
  }

  const std::vector<model::Entity*>& players = board_.getEntityManager().getPlayers();
  board_.moveEntities(players, dir);
}

void GameController::loadLevel(const std::string& filepath,
                               model::Board& board, std::size_t idx) {
  board.getEntityManager().clear();
  board = utils::LevelLoader::loadLevelFromFileByIndex(filepath, idx);
}

}  // namespace controller
