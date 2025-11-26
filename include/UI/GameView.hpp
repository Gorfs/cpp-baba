#ifndef VIEW_GAMEVIEW_HPP
#define VIEW_GAMEVIEW_HPP

#include <SFML/Graphics.hpp>

#include "Model/Board.hpp"
#include "Model/Entity.hpp"
#include "UI/AssetLoader.hpp"

namespace ui {

class GameView {
 public:
  GameView(sf::RenderWindow& window, ui::AssetLoader* assets = nullptr);

  void render(const model::Board& board);

  void clear();

  void display();

  void renderBackground(sf::Texture& backgroundTexture,
                        const model::Board& board);

 private:
  sf::RenderWindow& window_;
  ui::AssetLoader* assets_{nullptr};

  void drawEntity(const model::Entity* entity);
};

}  // namespace ui

#endif
