#ifndef UI_GAMEVIEW_HPP
#define UI_GAMEVIEW_HPP

#include <SFML/Graphics.hpp>

#include "Model/Board.hpp"
#include "Model/Entity.hpp"
#include "UI/AssetLoader.hpp"

namespace ui {

class GameView {
 public:
  explicit GameView(sf::RenderWindow& window,
                    const ui::AssetLoader* assets = nullptr);

  void renderBackground(const sf::Texture& backgroundTexture);
  void render(const model::Board& board);
  void clear();
  void display();

 private:
  sf::RenderWindow& window_;
  const ui::AssetLoader* assets_{nullptr};

  void drawEntity(const model::Entity* entity);
};

}  // namespace ui

#endif  // UI_GAMEVIEW_HPP
