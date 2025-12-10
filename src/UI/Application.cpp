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
      pauseFont_(),
      gameView_(window_, &assets_),
      menuView_(window_, pauseFont_),
      renderer_(window_, gameView_, menuView_, pauseFont_) {
  window_.setVerticalSyncEnabled(false);

  if (!assets_.loadAssets()) {
    throw std::runtime_error("Failed to load assets.");
  }

  if (!pauseFont_.loadFromFile("assets/arial.ttf")) {
    throw std::runtime_error("Failed to load font.");
  }

  // Initialize menu after font is loaded
  menuView_.init();

  // Register as observer (Observer pattern)
  gameManager_.addObserver(this);

  gameManager_.getGameState().setState(constants::GameState::Menu);
}

Application::~Application() {
  // Unregister observer
  gameManager_.removeObserver(this);
}

void Application::handleMenuEvent(const sf::Event& event) {
  menuView_.handleEvent(event);
  if (event.type == sf::Event::KeyPressed &&
      event.key.code == sf::Keyboard::Enter) {
    switch (menuView_.getSelectedItemIndex()) {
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

void Application::handleEvents() {
  sf::Event event;
  while (window_.pollEvent(event)) {
    if (event.type == sf::Event::Closed) {
      gameManager_.getGameState().setState(constants::GameState::Quit);
    }

    if (gameManager_.getGameState().isMenu()) {
      handleMenuEvent(event);
    } else if (event.type == sf::Event::KeyPressed ||
               event.type == sf::Event::KeyReleased) {
      controller::Input input = InputMapper::fromSFMLEvent(event);
      if (input != controller::Input::Unknown) {
        controller_.onInput(input);
      }
    }
  }
}

void Application::update() {
  // Check win condition and load next level
  if (gameManager_.getGameState().isPlaying() && gameManager_.getWinStatus()) {
    gameManager_.setWinStatus(false);
    gameManager_.loadNextLevel();
  }
}

void Application::render() {
  if (gameManager_.getGameState().isMenu()) {
    renderer_.renderMenu();
  } else if (gameManager_.getGameState().isPaused()) {
    renderer_.renderPausedGame(gameManager_);
  } else {
    renderer_.renderGame(gameManager_);
  }
}

int Application::run() {
  while (window_.isOpen() && !gameManager_.getGameState().shouldQuit()) {
    handleEvents();
    update();
    render();
  }
  return 0;
}

// Observer pattern: called when game state changes
void Application::onGameStateChanged() {
  // Automatically re-render when notified
  // This is where the Observer pattern shines!
  // No need to poll the model, it pushes updates to us
}

}  // namespace ui

