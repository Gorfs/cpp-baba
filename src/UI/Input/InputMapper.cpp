#include "UI/Input/InputMapper.hpp"

namespace ui {

controller::Input InputMapper::fromSFMLEvent(const sf::Event& event) {
  using Key = sf::Keyboard::Key;

  if (event.type == sf::Event::KeyPressed) {
    switch (event.key.code) {
      case Key::Left:
      case Key::A:
        return controller::Input::Left;
      case Key::Right:
      case Key::D:
        return controller::Input::Right;
      case Key::Up:
      case Key::W:
        return controller::Input::Up;
      case Key::Down:
      case Key::S:
        return controller::Input::Down;
      case Key::P:
        return controller::Input::Pause;
      case Key::Escape:
        return controller::Input::Escape;
      case Key::R:
        return controller::Input::Restart;
      case Key::Z:
        return controller::Input::Undo;
      case Key::LControl:
      case Key::RControl:
        return controller::Input::CtrlDown;
      default:
        break;
    }
  } else if (event.type == sf::Event::KeyReleased) {
    if (event.key.code == Key::LControl || event.key.code == Key::RControl) {
      return controller::Input::CtrlUp;
    }
  }

  return controller::Input::Unknown;
}

}  // namespace ui
