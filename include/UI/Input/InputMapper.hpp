#ifndef UI_INPUTMAPPER_HPP
#define UI_INPUTMAPPER_HPP

#include <SFML/Graphics.hpp>
#include "Controller/GameController.hpp"

namespace ui {

/**
 * @class InputMapper
 * @brief Stateless adapter converting SFML events to game inputs.
 *
 * InputMapper decouples the View layer (SFML) from the Controller layer
 * by translating platform-specific keyboard events into high-level game
 * commands.
 *
 * ## Key Bindings:
 * - **Movement**: Arrow keys OR WASD
 * - **Pause**: P or Escape
 * - **Restart**: R
 * - **Undo**: Z
 * - **Pull Modifier**: Ctrl (Down/Up events)
 *
 * ## Design:
 * - Pure function (static method, no state)
 * - Single responsibility: input translation only
 * - Extensible: add new mappings without changing Controller
 *
 * ## Usage:
 * @code
 * sf::Event event;
 * while (window.pollEvent(event)) {
 *   auto input = InputMapper::fromSFMLEvent(event);
 *   if (input != Input::Unknown) {
 *     controller.onInput(input);
 *   }
 * }
 * @endcode
 */
class InputMapper {
 public:
  /**
   * @brief Converts SFML event to game input command.
   * @param event SFML event (KeyPressed or KeyReleased).
   * @return Mapped Input enum, or Input::Unknown if not recognized.
   *
   * Handles:
   * - KeyPressed events → movement/action inputs
   * - KeyReleased events → CtrlUp (for PULL mechanic)
   * - Other events → Input::Unknown
   */
  static controller::Input fromSFMLEvent(const sf::Event& event);
};

}  // namespace ui

#endif  // UI_INPUTMAPPER_HPP
