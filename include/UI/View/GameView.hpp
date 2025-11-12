#ifndef VIEW_GAMEVIEW_HPP
#define VIEW_GAMEVIEW_HPP

#include <SFML/Graphics.hpp>
#include "Model/Board.hpp"
#include "Model/Entity.hpp"
#include "UI/AssetParser.hpp"

namespace view
{

  class GameView
  {
  public:
  GameView(sf::RenderWindow &window, const ui::AssetParser* assets = nullptr);

    void render(const model::Board &board);

    void clear();

    void display();

  private:
  sf::RenderWindow &window_;
  const ui::AssetParser* assets_ {nullptr};

    void drawEntity(const model::Entity *entity);
  };

}

#endif
