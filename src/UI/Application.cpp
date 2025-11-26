#include "UI/Application.hpp"

#include "Model/GameState.hpp"
#include "Utils/LevelLoader.hpp"

namespace ui {

Application::Application()
    : window_(
          sf::VideoMode(constants::WINDOW_WIDTH, constants::WINDOW_HEIGHT, 32),
          constants::APP_NAME),
      board_(0, 0),
      game_state_(),
      controller_(board_, game_state_),
      assets_("assets"),
      gameView_(window_, &assets_),
      pauseFontLoaded_(false),
      currentLevelIndex_(0),
      selectedMenuItemIndex_(0) {
  window_.setVerticalSyncEnabled(false);

  if (!assets_.loadAssets()) {
    throw std::runtime_error("Failed to load assets.");
  }

  pauseFontLoaded_ = pauseFont_.loadFromFile("assets/arial.ttf");
  if (!pauseFontLoaded_) {
    throw std::runtime_error("Failed to load font.");
  }

  menuTitle_.setFont(pauseFont_);
  menuTitle_.setString("Baba Is You");
  menuTitle_.setCharacterSize(64);
  menuTitle_.setFillColor(sf::Color::White);
  menuTitle_.setStyle(sf::Text::Bold);
  sf::FloatRect titleBounds = menuTitle_.getLocalBounds();
  menuTitle_.setOrigin(titleBounds.width / 2.f, titleBounds.height / 2.f);
  menuTitle_.setPosition(constants::WINDOW_WIDTH / 2.f,
                         constants::WINDOW_HEIGHT / 4.f);

  std::vector<std::string> items = {"Play", "Options", "Quit"};
  for (int i = 0; i < items.size(); ++i) {
    sf::Text menuItem;
    menuItem.setFont(pauseFont_);
    menuItem.setString(items[i]);
    menuItem.setCharacterSize(48);
    menuItem.setFillColor(sf::Color::White);
    sf::FloatRect itemBounds = menuItem.getLocalBounds();
    menuItem.setOrigin(itemBounds.width / 2.f, itemBounds.height / 2.f);
    menuItem.setPosition(constants::WINDOW_WIDTH / 2.f,
                         constants::WINDOW_HEIGHT / 2.f + i * 80);
    menuItems_.push_back(menuItem);
  }

  game_state_.setState(constants::GameState::Menu);
}

void Application::loadLevelAtIndex(std::size_t idx) {
  // On tente de charger le niveau idx depuis le fichier unique
  try {
    model::Board loaded = utils::LevelLoader::loadLevelFromFileByIndex(LEVELS_FILE, idx);
    controller_.loadLevel(loaded);
    selectControlledEntity();
    game_state_.setState(constants::GameState::Playing);
    currentLevelIndex_ = idx;
  } catch (const std::exception& e) {
    game_state_.setState(constants::GameState::Quit);
  }
}

void Application::loadNextLevel() {
  std::size_t next = currentLevelIndex_ + 1;
  // On tente de charger le niveau suivant
  try {
    model::Board loaded = utils::LevelLoader::loadLevelFromFileByIndex(LEVELS_FILE, next);
    controller_.loadLevel(loaded);
    selectControlledEntity();
    game_state_.setState(constants::GameState::Playing);
    currentLevelIndex_ = next;
  } catch (const std::exception& e) {
    game_state_.setState(constants::GameState::Quit);
  }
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
  window_.clear();
  window_.draw(menuTitle_);
  for (int i = 0; i < menuItems_.size(); ++i) {
    if (i == selectedMenuItemIndex_) {
      menuItems_[i].setFillColor(sf::Color::Red);
    } else {
      menuItems_[i].setFillColor(sf::Color::White);
    }
    window_.draw(menuItems_[i]);
  }
  window_.display();
}

int Application::run() {
  while (window_.isOpen() && !game_state_.shouldQuit()) {
    sf::Event event;
    while (window_.pollEvent(event)) {
      if (event.type == sf::Event::Closed) {
        game_state_.setState(constants::GameState::Quit);
      }
      if (game_state_.isMenu()) {
        if (event.type == sf::Event::KeyPressed) {
          if (event.key.code == sf::Keyboard::Up) {
            selectedMenuItemIndex_ =
                (selectedMenuItemIndex_ - 1 + menuItems_.size()) %
                menuItems_.size();
          } else if (event.key.code == sf::Keyboard::Down) {
            selectedMenuItemIndex_ =
                (selectedMenuItemIndex_ + 1) % menuItems_.size();
          } else if (event.key.code == sf::Keyboard::Enter) {
            switch (selectedMenuItemIndex_) {
              case 0:  // Play
                loadLevelAtIndex(currentLevelIndex_);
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
      } else if (event.type == sf::Event::KeyPressed) {
        controller::Input input = mapEventToInput(event);
        if (input == controller::Input::Restart) {
          loadLevelAtIndex(currentLevelIndex_);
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
        if (board_.hasWonLevel) {
          board_.hasWonLevel = false;
          loadNextLevel();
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

void Application::selectControlledEntity() {
  const std::vector<model::Entity*>& entities = board_.getEntityManager().getAllEntities();
  std::vector<model::Entity*> youEntities;
  youEntities.reserve(entities.size());
  for (size_t i = 0; i < entities.size(); ++i) {
    model::Entity* e = entities[i];
    if (e == nullptr) continue;
    if (e->hasProperty(constants::PropertyType::YOU)) {
      youEntities.push_back(e);
    }
  }
  controller_.setControlledEntities(youEntities);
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
