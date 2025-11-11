#ifndef VIEW_GAMEVIEW_HPP
#define VIEW_GAMEVIEW_HPP

#include <SFML/Graphics.hpp>
#include "Model/Board.hpp"
#include "Model/Entity.hpp"

namespace view
{

  class GameView
  {
  public:
    GameView(sf::RenderWindow &window);

    void render(const model::Board &board, const model::Entity *player);

    void clear();

    void display();

  private:
    sf::RenderWindow &window_;

    void drawEntity(const model::Entity *entity, bool isPlayer);
  };

}

#endif
