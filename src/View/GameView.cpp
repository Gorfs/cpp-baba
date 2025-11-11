#include "View/GameView.hpp"
#include "Config/Constants.hpp"

namespace view
{

  GameView::GameView(sf::RenderWindow &window)
      : window_(window)
  {
  }

  void GameView::clear()
  {
    window_.clear();
  }

  void GameView::display()
  {
    window_.display();
  }

  void GameView::render(const model::Board &board)
  {
    const std::vector<model::Entity *> &entities = board.getAllEntities();

    for (size_t i = 0; i < entities.size(); i++)
    {
      drawEntity(entities[i]);
    }
  }

  void GameView::drawEntity(const model::Entity *entity)
  {
    if (!entity)
      return;

    const model::Position &pos = entity->getBoardPosition();
    float pixel_x = static_cast<float>(pos.x() * config::TILE_SIZE);
    float pixel_y = static_cast<float>(pos.y() * config::TILE_SIZE);

    sf::CircleShape shape(15.f);

    if (entity->getComponent(config::PropertyType::YOU))
    {
      shape.setFillColor(sf::Color::Green); // Entité contrôlable
    }
    else if (entity->getComponent(config::PropertyType::STOP))
    {
      shape.setFillColor(sf::Color::Red); // Obstacle
    }
    else
    {
      shape.setFillColor(sf::Color::White); // Autre
    }

    shape.setPosition(pixel_x, pixel_y);
    window_.draw(shape);
  }

}
