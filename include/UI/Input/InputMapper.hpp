#ifndef UI_INPUTMAPPER_HPP
#define UI_INPUTMAPPER_HPP

#include <SFML/Graphics.hpp>
#include "Controller/GameController.hpp"

namespace ui {

/**
 * @class InputMapper
 * @brief Maps SFML events to controller inputs
 * Separates input mapping from application logic
 */
class InputMapper {
 public:
  static controller::Input fromSFMLEvent(const sf::Event& event);
};

}  // namespace ui

#endif  // UI_INPUTMAPPER_HPP
