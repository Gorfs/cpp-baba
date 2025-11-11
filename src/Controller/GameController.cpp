#include "Controller/GameController.hpp"
#include <SFML/Window/Keyboard.hpp>

namespace controller
{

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

    board_.moveEntity(&entity_, dir);
  }

} // namespace controller
