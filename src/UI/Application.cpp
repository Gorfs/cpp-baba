#include "UI/Application.hpp"

#include "Model/Components.hpp"

namespace ui {

Application::Application()
    : window_(sf::VideoMode(config::WINDOW_WIDTH, config::WINDOW_HEIGHT, 32),
              config::APP_NAME),
      board_(),
      controller_(board_),
      assets_("assets") {
  // disable v-sync
  window_.setVerticalSyncEnabled(false);

  if (!assets_.load()) {
    throw std::runtime_error("Failed to load assets.");
  }

  // Setup initial board
  model::Entity* player = new model::Entity(5, 5, config::EntityType::BABA);
  player->addComponent(new model::YouComponent());
  board_.addEntity(player);

  model::Entity* wall1 = new model::Entity(3, 3, config::EntityType::WALL);
  // wall1->addComponent(new model::StopComponent());
  wall1->addComponent(new model::YouComponent());
  wall1->addComponent(new model::StopComponent());
  board_.addEntity(wall1);

  model::Entity* wall2 = new model::Entity(7, 7, config::EntityType::WALL);
  wall2->addComponent(new model::StopComponent());
  board_.addEntity(wall2);

  model::Entity* rock = new model::Entity(10, 5, config::EntityType::ROCK);
  rock->addComponent(new model::StopComponent());
  board_.addEntity(rock);
  // pick which entities to control (all with YOU component)
  selectControlledEntity();
}

int Application::run() {
  while (window_.isOpen()) {
    sf::Event event;
    while (window_.pollEvent(event)) {
      if (event.type == sf::Event::Closed) window_.close();
      if (event.type == sf::Event::KeyPressed)
        controller_.onKey(event.key.code);
    }

    board_.update();

    window_.clear();
    drawEntities();
    window_.display();
  }
  return 0;
}

void Application::selectControlledEntity() {
  const std::vector<model::Entity*>& entities = board_.getAllEntities();
  std::vector<model::Entity*> youEntities;
  youEntities.reserve(entities.size());
  for (size_t i = 0; i < entities.size(); ++i) {
    model::Entity* e = entities[i];
    if (e == nullptr) continue;
    if (e->getComponent(config::PropertyType::YOU) != nullptr) {
      youEntities.push_back(e);
    }
  }
  controller_.setControlledEntities(youEntities);
}

void Application::drawEntities() {
  const std::vector<model::Entity*>& entities = board_.getAllEntities();
  for (const model::Entity* e : entities) {
    if (!e) continue;
    const model::Position& pos = e->getBoardPosition();
    float px = static_cast<float>(pos.x() * config::TILE_SIZE * config::SCALE);
    float py = static_cast<float>(pos.y() * config::TILE_SIZE * config::SCALE);

    sf::Sprite sprite;
    switch (e->getType()) {
      case config::EntityType::BABA:
        sprite = assets_.getBabaSprite();
        break;
      case config::EntityType::WALL:
        sprite = assets_.getWallSprite();
        break;
      case config::EntityType::LAVA:
        sprite = assets_.getLavaSprite();
        break;
      case config::EntityType::WATER:
        sprite = assets_.getWaterSprite();
        break;
      case config::EntityType::FLAG:
        sprite = assets_.getFlagSprite();
        break;
      default:
        break;
    }
    sprite.setPosition(px + config::TILE_SIZE / 2.f * config::SCALE,
                       py + config::TILE_SIZE / 2.f * config::SCALE);
    window_.draw(sprite);
  }
}

}  // namespace ui
