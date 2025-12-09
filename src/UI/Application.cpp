#include "UI/Application.hpp"

#include <iostream>
#include <stdexcept>

namespace ui {

Application::Application()
    : window_(
          sf::VideoMode(constants::WINDOW_WIDTH, constants::WINDOW_HEIGHT, 32),
          constants::APP_NAME),
      gameManager_(),
      controller_(gameManager_),
      assets_("assets"),
      gameView_(window_, &assets_),
      menuView_(nullptr),
      pauseFontLoaded_(false) {
  window_.setVerticalSyncEnabled(false);

  if (!assets_.loadAssets()) {
    throw std::runtime_error("Failed to load assets.");
  }

  pauseFontLoaded_ = pauseFont_.loadFromFile("assets/arial.ttf");
  if (!pauseFontLoaded_) {
    throw std::runtime_error("Failed to load font.");
  }

  // Create menu after font is loaded
  menuView_ = new MenuView(window_, pauseFont_);
  gameManager_.getGameState().setState(constants::GameState::Menu);
}

Application::~Application() { delete menuView_; }

void Application::drawPauseOverlay() {
  sf::RectangleShape overlay(
      sf::Vector2f(constants::WINDOW_WIDTH, constants::WINDOW_HEIGHT));
  overlay.setFillColor(sf::Color(0, 0, 0, 128));
  window_.draw(overlay);

  if (!pauseFontLoaded_) return;

  sf::Text pausedText("PAUSED", pauseFont_, 48);
  pausedText.setFillColor(sf::Color::White);
  pausedText.setStyle(sf::Text::Bold);
  sf::FloatRect textBounds = pausedText.getLocalBounds();
  pausedText.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
  pausedText.setPosition(constants::WINDOW_WIDTH / 2.f,
                         constants::WINDOW_HEIGHT / 2.f);

  sf::Text restart("Press R to Restart Level", pauseFont_, 24);
  restart.setFillColor(sf::Color::White);
  sf::FloatRect restartBounds = restart.getLocalBounds();
  restart.setOrigin(restartBounds.width / 2.f, restartBounds.height / 2.f);
  restart.setPosition(constants::WINDOW_WIDTH / 2.f,
                      constants::WINDOW_HEIGHT / 2.f + 50.f);

  window_.draw(pausedText);
  window_.draw(restart);
}

void Application::drawMainMenu() const { menuView_->render(); }

void Application::handleMenuEvent(const sf::Event& event) {
  menuView_->handleEvent(event);
  if (event.type == sf::Event::KeyPressed &&
      event.key.code == sf::Keyboard::Enter) {
    switch (menuView_->getSelectedItemIndex()) {
      case 0:  // Play
        try {
          gameManager_.loadLevelAtIndex(0);
          gameManager_.getGameState().setState(constants::GameState::Playing);
        } catch (const std::exception& e) {
          gameManager_.getGameState().setState(constants::GameState::Quit);
        }
        break;
      case 1:  // Options
        // TODO: options in the future
        break;
      case 2:  // Quit
        gameManager_.getGameState().setState(constants::GameState::Quit);
        break;
    }
  }
}

int Application::run() {
  while (window_.isOpen() && !gameManager_.getGameState().shouldQuit()) {
    sf::Event event;
    while (window_.pollEvent(event)) {
      if (event.type == sf::Event::Closed) {
        gameManager_.getGameState().setState(constants::GameState::Quit);
      }

      if (gameManager_.getGameState().isMenu()) {
        handleMenuEvent(event);
      } else if (event.type == sf::Event::KeyPressed || event.type == sf::Event::KeyReleased) {
        controller::Input input = mapEventToInput(event);
        if (input == controller::Input::Restart) {
          try {
            // reload the current level
            gameManager_.loadLevelAtIndex(gameManager_.getCurrentLevelIndex());
          } catch (const std::exception& e) {
            gameManager_.getGameState().setState(constants::GameState::Quit);
          }
        } else if (input != controller::Input::Unknown) {
          controller_.onInput(input);
        }
      }
    }

    if (gameManager_.getGameState().isMenu()) {
      drawMainMenu();
    } else {
      if (gameManager_.getGameState().isPlaying()) {
        if (gameManager_.getWinStatus()) {
          gameManager_.setWinStatus(false);
          gameManager_.loadNextLevel();
        }
      }

      gameView_.clear();
      gameView_.render(gameManager_);

      if (gameManager_.getGameState().isPaused()) {
        drawPauseOverlay();
      }

      gameView_.display();
    }
  }
  return 0;
}

controller::Input Application::mapEventToInput(const sf::Event& event) const {
  using Key = sf::Keyboard::Key;
  if (event.type == sf::Event::KeyPressed) {
    switch (event.key.code) {
      case Key::Left:
        return controller::Input::Left;
      case Key::Right:
        return controller::Input::Right;
      case Key::Up:
        return controller::Input::Up;
      case Key::Down:
        return controller::Input::Down;
      case Key::Escape:
        return controller::Input::Escape;
      case Key::P:
        return controller::Input::Pause;
      case Key::R:
        return controller::Input::Restart;
      case Key::LShift:
        return controller::Input::CtrlDown;
      default:
        return controller::Input::Unknown;
    }
  } else if (event.type == sf::Event::KeyReleased) {
    switch (event.key.code) {
      case Key::LShift:
        return controller::Input::CtrlUp;
      case Key::Z:
        return controller::Input::Undo;
      default:
        return controller::Input::Unknown;
    }
  }
  return controller::Input::Unknown;
}

}  // namespace ui
