#ifndef MODEL_GAMESTATE_HPP
#define MODEL_GAMESTATE_HPP

#include "Utils/Constants.hpp"
#include "store/Board.hpp"
#include "manager/EntityManager.hpp"

namespace model {

/**
 * @class GameState
 * @brief Manages high-level game flow state machine.
 *
 * GameState tracks which mode the game is in:
 * - **Menu**: Title screen, level selection
 * - **Playing**: Active gameplay
 * - **Paused**: Game paused (typically via Escape/P key)
 * - **Quit**: Application should terminate
 *
 * ## State Transitions:
 * - Menu → Playing: User selects "Play" from menu
 * - Playing ←→ Paused: Toggle via pause input
 * - Any → Quit: User selects "Quit" or closes window
 *
 * ## Design:
 * - Simple enum-based state machine
 * - No complex transition validation (assumes UI enforces valid transitions)
 * - Lightweight value type (4 bytes)
 *
 * ## Win Condition:
 * - hasPlayerWon() checks if any YOU entity overlaps WIN entity
 * - Separate from state enum (can win while Playing)
 */
class GameState {
public:
  /**
   * @brief Initializes to Menu state.
   */
  GameState() : current_state_(constants::GameState::Menu) {}

  /**
   * @brief Returns current state enum value.
   */
  constants::GameState getCurrentState() const { return current_state_; }

  /**
   * @brief Sets state directly.
   * @param state New state to transition to.
   */
  void setState(constants::GameState state) { current_state_ = state; }

  /** @brief Checks if in Playing state. */
  bool isPlaying() const {
    return current_state_ == constants::GameState::Playing;
  }

  /** @brief Checks if in Paused state. */
  bool isPaused() const { return current_state_ == constants::GameState::Paused; }

  /** @brief Checks if in Menu state. */
  bool isMenu() const { return current_state_ == constants::GameState::Menu; }

  /** @brief Checks if in Quit state (app should exit). */
  bool shouldQuit() const { return current_state_ == constants::GameState::Quit; }

  /**
   * @brief Checks if any YOU entity is on a WIN entity.
   * @param entityManager For querying entities.
   * @return true if win condition met.
   */
  bool hasPlayerWon(const EntityManager& entityManger);

  /**
   * @brief Toggles between Playing and Paused states.
   * @note No effect if in Menu or Quit state.
   */
  void togglePause() {
    if (current_state_ == constants::GameState::Playing) {
      current_state_ = constants::GameState::Paused;
    } else if (current_state_ == constants::GameState::Paused) {
      current_state_ = constants::GameState::Playing;
    }
  }

private:
  constants::GameState current_state_;  ///< Current state enum value
};

} // namespace model

#endif // MODEL_GAMESTATE_HPP
