#include "UI/Application.hpp"
#include "Config/Constants.hpp"

namespace ui
{

  Application::Application()
      : window_(sf::VideoMode(config::WINDOW_WIDTH, config::WINDOW_HEIGHT, 32), config::APP_NAME),
        board_(),
        playerEntity_(new model::Entity(5, 5, config::EntityType::BABA)),
        controller_(*playerEntity_)
  {
    window_.setVerticalSyncEnabled(false);

    board_.addEntity(playerEntity_);

    // just pour test le entitty et le board
    board_.addEntity(new model::Entity(3, 3, config::EntityType::WALL));
    board_.addEntity(new model::Entity(7, 7, config::EntityType::WALL));
    board_.addEntity(new model::Entity(10, 5, config::EntityType::ROCK));
  }

  int Application::run()
  {
    while (window_.isOpen())
    {
      sf::Event event;
      while (window_.pollEvent(event))
      {
        if (event.type == sf::Event::Closed)
          window_.close();
        if (event.type == sf::Event::KeyPressed)
          controller_.onKey(event.key.code);
      }

      board_.update();

      window_.clear();

      const std::vector<model::Entity *> &entities = board_.getAllEntities();
      for (size_t i = 0; i < entities.size(); i++)
      {
        const model::Position &pos = entities[i]->getBoardPosition();
        float pixel_x = static_cast<float>(pos.x() * config::TILE_SIZE);
        float pixel_y = static_cast<float>(pos.y() * config::TILE_SIZE);

        sf::CircleShape shape(15.f);

        if (entities[i] == playerEntity_)
          shape.setFillColor(sf::Color::Green);
        else
          shape.setFillColor(sf::Color::Red);

        shape.setPosition(pixel_x, pixel_y);
        window_.draw(shape);
      }

      window_.display();
    }
    return 0;
  }

} // namespace ui
