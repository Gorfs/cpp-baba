#include "Controller/GameController.hpp"
#include <SFML/Window/Keyboard.hpp>

namespace controller
{

  void GameController::setControlledEntities(const std::vector<model::Entity *> &entities)
  {
    controlled_.clear();
    for (size_t i = 0; i < entities.size(); ++i) {
      model::Entity *e = entities[i];
      if (e != nullptr) {
        controlled_.push_back(e);
      }
    }
  }

  void GameController::addControlledEntity(model::Entity &entity)
  {
    controlled_.push_back(&entity);
  }

  void GameController::clearControlledEntities()
  {
    controlled_.clear();
  }

  void GameController::onKey(int keyCode)
  {
    using sf::Keyboard;
    config::Direction dir = config::Direction::Left;

    switch (keyCode)
    {
    case Keyboard::Left:
      dir = config::Direction::Left;
      break;
    case Keyboard::Right:
      dir = config::Direction::Right;
      break;
    case Keyboard::Up:
      dir = config::Direction::Up;
      break;
    case Keyboard::Down:
      dir = config::Direction::Down;
      break;
    default:
      return;
    }

    // Move all controlled entities
    for (size_t i = 0; i < controlled_.size(); ++i) {
      model::Entity *e = controlled_[i];
      if (e != nullptr) {
        board_.moveEntity(e, dir);
      }
    }
  }

} // namespace controller
