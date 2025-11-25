#ifndef VIEW_GAMEVIEW_HPP
#define VIEW_GAMEVIEW_HPP

#include "Model/Board.hpp"
#include "Model/Entity.hpp"
#include "UI/AssetLoader.hpp"
#include <SFML/Graphics.hpp>

namespace ui {

class GameView {
public:
  GameView(sf::RenderWindow &window, const ui::AssetLoader *assets = nullptr);

  void render(const model::Board &board);

  void clear();

  void display();

  void renderBackground(const sf::Texture& backgroundTexture, const model::Board& board);

private:
  sf::RenderWindow &window_;
  const ui::AssetLoader *assets_{nullptr};

  void drawEntity(const model::Entity *entity);
};

} // namespace view

#endif
