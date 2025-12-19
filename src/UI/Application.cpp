#include "UI/Application.hpp"
#include "Utils/Constants.hpp"
#include "Utils/Logger.hpp"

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
      victoryView_(window_, pauseFont_),
      settingsView_(window_, pauseFont_),
      renderer_(window_, gameView_, menuView_, victoryView_, settingsView_, pauseFont_),
      isBackgroundEnabled_(true) {
  window_.setVerticalSyncEnabled(false);

  if (!assets_.loadAssets()) {
    utils::log(utils::LogLevel::ERROR, "Failed to load assets.");
  }

  if (!pauseFont_.loadFromFile("assets/arial.ttf")) {
    utils::log(utils::LogLevel::ERROR, "Failed to load font.");
  }

  // Initialize menu after font is loaded
  menuView_.init();
  victoryView_.init();
  settingsView_.init();

  // Register as observer (Observer pattern)
  gameManager_.addObserver(this);

  gameManager_.setState(constants::GameState::Menu);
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
          gameManager_.setState(constants::GameState::Playing);
        } catch (const std::exception& e) {
          gameManager_.setState(constants::GameState::Quit);
        }
        break;
      case 1:  // Options
        settingsView_.updateMenuText(isBackgroundEnabled_);
        gameManager_.setState(constants::GameState::Settings);
        break;
      case 2:  // Quit
        gameManager_.setState(constants::GameState::Quit);
        break;
    }
  }
}

void Application::handleVictoryEvent(const sf::Event& event) {
  victoryView_.handleEvent(event);
  if (event.type == sf::Event::KeyPressed &&
      event.key.code == sf::Keyboard::Enter) {
    switch (victoryView_.getSelectedItemIndex()) {
      case 0:  // Return to Menu
        victoryView_.resetSelection();
        gameManager_.setState(constants::GameState::Menu);
        break;
      case 1:  // Quit
        gameManager_.setState(constants::GameState::Quit);
        break;
    }
  }
}

void Application::handleSettingsEvent(const sf::Event& event) {
  settingsView_.handleEvent(event);
  if (event.type == sf::Event::KeyPressed &&
      event.key.code == sf::Keyboard::Enter) {
    if (settingsView_.getSelectedItemIndex() == 0) { // Background toggle
      isBackgroundEnabled_ = !isBackgroundEnabled_;
      settingsView_.updateMenuText(isBackgroundEnabled_);
      gameView_.setShowBackground(isBackgroundEnabled_);
    } else if (settingsView_.getSelectedItemIndex() == 1) { // Back
      settingsView_.resetSelection();
      gameManager_.setState(constants::GameState::Menu);
    }
  }
}

void Application::handleEvents() {
  sf::Event event;
  while (window_.pollEvent(event)) {
    if (event.type == sf::Event::Closed) {
      gameManager_.setState(constants::GameState::Quit);
    }

    if (gameManager_.isMenu()) {
      handleMenuEvent(event);
    } else if (gameManager_.getState() == constants::GameState::Victory) {
      handleVictoryEvent(event);
    } else if (gameManager_.getState() == constants::GameState::Settings) {
      handleSettingsEvent(event);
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
  if (gameManager_.isPlaying() && gameManager_.getWinStatus()) {
    gameManager_.resetWinStatus();
    gameManager_.loadNextLevel();
  }
}

void Application::render() {
  if (gameManager_.isMenu()) {
    renderer_.renderMenu();
  } else if (gameManager_.getState() == constants::GameState::Victory) {
    renderer_.renderVictory();
  } else if (gameManager_.getState() == constants::GameState::Settings) {
    renderer_.renderSettings();
  } else if (gameManager_.isPaused()) {
    renderer_.renderPausedGame(gameManager_.getRenderData());
  } else {
    renderer_.renderGame(gameManager_.getRenderData());
  }
}

int Application::run() {
  while (window_.isOpen() && !gameManager_.shouldQuit()) {
    handleEvents();
    update();
    render();
  }
  return 0;
}

// Observer pattern: called when game state changes
void Application::onGameStateChanged() {
}

}  // namespace ui

