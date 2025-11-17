#include "UI/Application.hpp"

#include "Model/Components.hpp"
#include "Model/GameState.hpp"

namespace ui {

Application::Application()
    : window_(
          sf::VideoMode(constants::WINDOW_WIDTH, constants::WINDOW_HEIGHT, 32),
          constants::APP_NAME),
      board_(), game_state_(), controller_(board_, game_state_),
      assets_("assets"), gameView_(window_, &assets_), pauseFontLoaded_(false) {
  window_.setVerticalSyncEnabled(false);

  if (!assets_.loadAssets()) {
    throw std::runtime_error("Failed to load assets.");
  }

  pauseFontLoaded_ =
      pauseFont_.loadFromFile("assets/arial.ttf") ||
      pauseFont_.loadFromFile("/mnt/c/Windows/Fonts/arial.ttf") ||
      pauseFont_.loadFromFile(
          "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf");

  controller_.loadLevel("levels/level1.json", board_);
  selectControlledEntity();
  game_state_.setState(constants::GameState::Playing);
}

void Application::setupLevel() {
  model::Entity *player = new model::Entity(5, 5, constants::EntityType::BABA);
  player->addComponent(new model::YouComponent());
  board_.addEntity(player);

  model::Entity *wall1 = new model::Entity(3, 3, constants::EntityType::WALL);
  wall1->addComponent(new model::YouComponent());
  wall1->addComponent(new model::StopComponent());
  board_.addEntity(wall1);

  model::Entity *wall2 = new model::Entity(7, 7, constants::EntityType::WALL);
  wall2->addComponent(new model::StopComponent());
  board_.addEntity(wall2);

  model::Entity *rock = new model::Entity(10, 5, constants::EntityType::ROCK);
  rock->addComponent(new model::StopComponent());
  board_.addEntity(rock);
}

void Application::drawPauseOverlay() {
  // Simple overlay semi-transparent
  sf::RectangleShape overlay(
      sf::Vector2f(constants::WINDOW_WIDTH, constants::WINDOW_HEIGHT));
  overlay.setFillColor(sf::Color(0, 0, 0, 128));
  window_.draw(overlay);

  if (!pauseFontLoaded_) {
    return; // Si la font n'a pas pu être chargée, ne rien afficher
  }

  sf::Text pausedText("PAUSED", pauseFont_, 48);
  pausedText.setFillColor(sf::Color::White);
  pausedText.setStyle(sf::Text::Bold);

  sf::FloatRect textBounds = pausedText.getLocalBounds();
  pausedText.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
  pausedText.setPosition(constants::WINDOW_WIDTH / 2.f,
                         constants::WINDOW_HEIGHT / 2.f);

  window_.draw(pausedText);
}

int Application::run() {
  while (window_.isOpen() && !game_state_.shouldQuit()) {
    sf::Event event;
    while (window_.pollEvent(event)) {
      if (event.type == sf::Event::Closed) {
        game_state_.setState(constants::GameState::Quit);
      }
      if (event.type == sf::Event::KeyPressed) {
        controller_.onKey(event.key.code);
      }
    }

    if (game_state_.isPlaying()) {
      board_.update();
    }

    gameView_.clear();
    gameView_.render(board_);

    // Afficher un overlay si en pause
    if (game_state_.isPaused()) {
      drawPauseOverlay();
    }

    gameView_.display();
  }
  return 0;
}

void Application::selectControlledEntity() {
  const std::vector<model::Entity *> &entities = board_.getAllEntities();
  std::vector<model::Entity *> youEntities;
  youEntities.reserve(entities.size());
  for (size_t i = 0; i < entities.size(); ++i) {
    model::Entity *e = entities[i];
    if (e == nullptr)
      continue;
    if (e->getComponent(constants::PropertyType::YOU) != nullptr) {
      youEntities.push_back(e);
    }
  }
  controller_.setControlledEntities(youEntities);
}

} // namespace ui
