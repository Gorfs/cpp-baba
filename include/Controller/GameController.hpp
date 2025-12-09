#ifndef CONTROLLER_GAMECONTROLLER_HPP
#define CONTROLLER_GAMECONTROLLER_HPP

#include "../Model/manager/GameManager.hpp"

namespace controller {

enum class Input { Left,
                   Right,
                   Up,
                   Down,
                   Pause,
                   Escape,
                   Restart,
                   Undo,
                   CtrlDown,
                   CtrlUp,
                   Unknown };

class GameController {
 public:
  explicit GameController(model::GameManager& gameManager)
      : gameManager_(gameManager) {}

  void onInput(Input input);

 private:
  model::GameManager& gameManager_;  // reference to the game manager
};

}  // namespace controller

#endif  // CONTROLLER_GAMECONTROLLER_HPP
