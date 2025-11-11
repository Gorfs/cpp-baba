#include "UI/Application.hpp"
#include "Config/Constants.hpp"
#include "Model/Components.hpp"

namespace ui
{

  Application::Application()
      : window_(sf::VideoMode(config::WINDOW_WIDTH, config::WINDOW_HEIGHT, 32), config::APP_NAME),
        board_(),
        playerEntity_(new model::Entity(5, 5, config::EntityType::BABA)),
        controller_(*playerEntity_, board_),
  view_(window_, &assets_),
        assets_("assets")
  {
    window_.setVerticalSyncEnabled(false);

    // load assets (sprites) once
    assets_.load();

    // Setup initial board
    playerEntity_->addComponent(new model::YouComponent());
    board_.addEntity(playerEntity_);

    model::Entity *wall1 = new model::Entity(3, 3, config::EntityType::WALL);
    wall1->addComponent(new model::StopComponent());
    board_.addEntity(wall1);

    model::Entity *wall2 = new model::Entity(7, 7, config::EntityType::WALL);
    wall2->addComponent(new model::StopComponent());
    board_.addEntity(wall2);

    model::Entity *rock = new model::Entity(10, 5, config::EntityType::ROCK);
    rock->addComponent(new model::StopComponent());
    board_.addEntity(rock);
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

      view_.clear();
      view_.render(board_);
      view_.display();
    }
    return 0;
  }

} // namespace ui
