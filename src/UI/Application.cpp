#include "UI/Application.hpp"
#include "Config/Constants.hpp"

namespace ui
{

  Application::Application()
      : window_(sf::VideoMode(config::WINDOW_WIDTH, config::WINDOW_HEIGHT, 32), config::APP_NAME),
        entity_(0, 0),
        controller_(entity_)
  {
    window_.setVerticalSyncEnabled(false); // désactive V-Sync
  }
  int Application::run()
  {
    sf::CircleShape shape(20.f);
    shape.setFillColor(sf::Color::Green);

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
      // update visual position from entity board position
      std::pair<int, int> pos = entity_.getBoardPosition();
      float pixel_x = static_cast<float>(pos.first * config::TILE_SIZE);
      float pixel_y = static_cast<float>(pos.second * config::TILE_SIZE);
      shape.setPosition(pixel_x, pixel_y);
      window_.clear();
      window_.draw(shape);
      window_.display();
    }
    return 0;
  }

} // namespace ui
