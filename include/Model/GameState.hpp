#ifndef MODEL_GAMESTATE_HPP
#define MODEL_GAMESTATE_HPP

#include "Config/Constants.hpp"

namespace model {

class GameState {
 public:
  GameState() : current_state_(config::GameState::Menu) {}

  config::GameState getCurrentState() const { return current_state_; }

  void setState(config::GameState state) { current_state_ = state; }

  bool isPlaying() const {
    return current_state_ == config::GameState::Playing;
  }
  bool isPaused() const { return current_state_ == config::GameState::Paused; }
  bool isMenu() const { return current_state_ == config::GameState::Menu; }
  bool shouldQuit() const { return current_state_ == config::GameState::Quit; }

  void togglePause() {
    if (current_state_ == config::GameState::Playing) {
      current_state_ = config::GameState::Paused;
    } else if (current_state_ == config::GameState::Paused) {
      current_state_ = config::GameState::Playing;
    }
  }

 private:
  config::GameState current_state_;
};

}  // namespace model

#endif  // MODEL_GAMESTATE_HPP
