#include "Controller/GameController.hpp"
#include <iostream>

namespace controller {
  

void GameController::onInput(Input input) {
  // Toggle pause/escape
  if (input == Input::Escape || input == Input::Pause) {
    gameManager_.togglePause();
    return;
  }

  // Restart current level
  if (input == Input::Restart) {
    gameManager_.loadLevelAtIndex(gameManager_.getCurrentLevelIndex());
    return;
  }
  
  if (input == Input::CtrlDown || input == Input::CtrlUp){
    gameManager_.setCtrlModifier(input == Input::CtrlDown);
    return;
  }

  // Undo last move
  if (input == Input::Undo) {
    gameManager_.undoLastMove();
    return;
  }

  if (!gameManager_.getGameState().isPlaying()) return;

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

  gameManager_.playerMove(dir);
}

}  // namespace controller
