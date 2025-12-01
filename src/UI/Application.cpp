#include "UI/Application.hpp"

#include "Model/GameState.hpp"

namespace ui {

Application::Application()
    : window_(
          sf::VideoMode(constants::WINDOW_WIDTH, constants::WINDOW_HEIGHT, 32),
          constants::APP_NAME),
      board_(10, 10),  // taille initial, va etre changer
      game_state_(),
      levelManager_("levels/levels.json"),
      controller_(board_, game_state_),
      assets_("assets"),
      gameView_(window_, &assets_),
      pauseFontLoaded_(false),
      menuView_(nullptr) {
  window_.setVerticalSyncEnabled(false);

  if (!assets_.loadAssets()) {
    throw std::runtime_error("Failed to load assets.");
  }

  pauseFontLoaded_ = pauseFont_.loadFromFile("assets/arial.ttf");
  if (!pauseFontLoaded_) {
    throw std::runtime_error("Failed to load font.");
  }

  // Créer menuView_ APRÈS avoir chargé la font
  menuView_ = new MenuView(window_, pauseFont_);

  game_state_.setState(constants::GameState::Menu);
}

Application::~Application() {
  delete menuView_;
}

void Application::onLevelLoaded() {
  controller_.selectControlledEntities();
  game_state_.setState(constants::GameState::Playing);
}

void Application::drawPauseOverlay() {
  // Simple overlay semi-transparent
  sf::RectangleShape overlay(
      sf::Vector2f(constants::WINDOW_WIDTH, constants::WINDOW_HEIGHT));
  overlay.setFillColor(sf::Color(0, 0, 0, 128));
  window_.draw(overlay);

  if (!pauseFontLoaded_) {
    return;  // Si la font n'a pas pu être chargée, ne rien afficher
  }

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

void Application::drawMainMenu() {
  menuView_->render();
}

void Application::handleMenuEvent(const sf::Event& event) {
  menuView_->handleEvent(event);
  if (event.type == sf::Event::KeyPressed &&
      event.key.code == sf::Keyboard::Enter) {
    switch (menuView_->getSelectedItemIndex()) {
      case 0:  // Play
        try {
          board_ = levelManager_.loadLevel(0);
          controller_.loadLevel(board_);
          onLevelLoaded();
        } catch (const std::exception& e) {
          game_state_.setState(constants::GameState::Quit);
        }
        break;
      case 1:  // Options
        // TODO option menu plus tard
        break;
      case 2:  // Quit
        game_state_.setState(constants::GameState::Quit);
        break;
    }
  }
}

int Application::run() {
  while (window_.isOpen() && !game_state_.shouldQuit()) {
    sf::Event event;
    while (window_.pollEvent(event)) {
      if (event.type == sf::Event::Closed) {
        game_state_.setState(constants::GameState::Quit);
      }
      if (game_state_.isMenu()) {
        handleMenuEvent(event);
      } else if (event.type == sf::Event::KeyPressed) {
        controller::Input input = mapEventToInput(event);
        if (input == controller::Input::Restart) {
          try {
            board_ = levelManager_.restartCurrentLevel();
            controller_.loadLevel(board_);
            onLevelLoaded();
          } catch (const std::exception& e) {
            game_state_.setState(constants::GameState::Quit);
          }
        } else if (input != controller::Input::Unknown) {
          controller_.onInput(input);
        }
      }
    }

    if (game_state_.isMenu()) {
      drawMainMenu();
    } else {
      if (game_state_.isPlaying()) {
        board_.getEntityManager().update();
        board_.update();
        if (board_.getWinStatus()) {
          board_.setWinStatus(false);
          if (levelManager_.hasNextLevel()) {
            try {
              board_ = levelManager_.loadNextLevel();
              controller_.loadLevel(board_);
              onLevelLoaded();
            } catch (const std::exception& e) {
              game_state_.setState(constants::GameState::Quit);
            }
          } else {
            game_state_.setState(constants::GameState::Quit);
          }
        }
      }

      gameView_.clear();
      gameView_.render(board_);

      if (game_state_.isPaused()) {
        drawPauseOverlay();
      }

      gameView_.display();
    }
  }
  return 0;
}

controller::Input Application::mapEventToInput(const sf::Event& event) const {
  if (event.type != sf::Event::KeyPressed) return controller::Input::Unknown;
  using Key = sf::Keyboard::Key;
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
    default:
      return controller::Input::Unknown;
  }
}

}  // namespace ui
