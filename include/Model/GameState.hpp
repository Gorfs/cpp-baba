#ifndef MODEL_GAMESTATE_HPP
#define MODEL_GAMESTATE_HPP

#include "Utils/Constants.hpp"
#include "store/Board.hpp"
#include "manager/EntityManager.hpp"

namespace model {

class GameState {
public:
  GameState() : current_state_(constants::GameState::Menu) {}

  constants::GameState getCurrentState() const { return current_state_; }

  void setState(constants::GameState state) { current_state_ = state; }

  bool isPlaying() const {
    return current_state_ == constants::GameState::Playing;
  }
  bool isPaused() const { return current_state_ == constants::GameState::Paused; }
  bool isMenu() const { return current_state_ == constants::GameState::Menu; }
  bool shouldQuit() const { return current_state_ == constants::GameState::Quit; }
  bool hasPlayerWon(const EntityManager& entityManger);

  void togglePause() {
    if (current_state_ == constants::GameState::Playing) {
      current_state_ = constants::GameState::Paused;
    } else if (current_state_ == constants::GameState::Paused) {
      current_state_ = constants::GameState::Playing;
    }
  }

private:
  constants::GameState current_state_;
};

} // namespace model

#endif // MODEL_GAMESTATE_HPP
