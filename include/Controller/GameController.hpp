#ifndef CONTROLLER_GAMECONTROLLER_HPP
#define CONTROLLER_GAMECONTROLLER_HPP

#include "Model/manager/GameManager.hpp"

namespace controller {

/**
 * @enum Input
 * @brief Enumeration of all possible player input commands.
 *
 * Maps high-level user actions to game commands. Unknown represents
 * unrecognized or unmapped input events.
 */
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

/**
 * @class GameController
 * @brief Input handler that translates player commands into game actions.
 *
 * Acts as an adapter between the UI input layer and the game model. It receives
 * high-level Input events and delegates them to the GameManager for execution.
 *
 * ## Ownership & Lifetime:
 * - Stores a **non-owning reference** to GameManager (gameManager_).
 * - The controller MUST NOT outlive the referenced GameManager.
 * - Typical usage: instantiate controller after GameManager, ensure GameManager
 *   is destroyed after controller (or use same scope).
 *
 * ## Copy/Move Semantics:
 * - Contains a reference member, so default copy/move are disabled.
 * - Use explicit constructor with a valid GameManager reference.
 *
 * ## Threading:
 * - NOT thread-safe. All calls to onInput() must be serialized.
 * - onInput() triggers synchronous game state changes (move, pause, undo),
 *   which may invoke observer notifications and complex model updates.
 *
 * ## Usage Example:
 * @code
 * model::GameManager manager;
 * controller::GameController ctrl(manager);
 * ctrl.onInput(Input::Left);  // Player moves left
 * @endcode
 */
class GameController {
 public:
  /**
   * @brief Constructs a controller bound to the given GameManager.
   * @param gameManager Reference to the GameManager this controller will command.
   *                    Must remain valid for the controller's lifetime.
   */
  explicit GameController(model::GameManager& gameManager)
      : gameManager_(gameManager) {}

  // Rule of Three: Disable copying (contains reference member)
  GameController(const GameController&) = delete;
  GameController& operator=(const GameController&) = delete;

  /**
   * @brief Processes a player input command.
   * @param input The input action to handle (movement, pause, restart, etc.).
   *
   * Depending on the input:
   * - Directional inputs (Left/Right/Up/Down) trigger player movement.
   * - Pause/Escape toggles pause state.
   * - Restart reloads the current level.
   * - Undo reverts the last move.
   * - CtrlDown/CtrlUp track modifier key state for pull mechanics.
   *
   * @note This method may trigger heavy operations (level loading, undo snapshots).
   *       Avoid calling from performance-critical loops.
   */
  void onInput(Input input);

 private:
  model::GameManager& gameManager_;  ///< Non-owning reference to the game manager
};

}  // namespace controller

#endif  // CONTROLLER_GAMECONTROLLER_HPP
