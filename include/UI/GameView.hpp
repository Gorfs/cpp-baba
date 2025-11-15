#ifndef UI_GAMEVIEW_HPP
#define UI_GAMEVIEW_HPP

#include <SFML/Graphics.hpp>

#include "Model/Board.hpp"
#include "Model/Entity.hpp"
#include "UI/AssetParser.hpp"

namespace ui {

class GameView {
 public:
  explicit GameView(sf::RenderWindow& window,
                    const ui::AssetParser* assets = nullptr);

  void render(const model::Board& board);
  void clear();
  void display();

 private:
  sf::RenderWindow& window_;
  const ui::AssetParser* assets_{nullptr};

  void drawEntity(const model::Entity* entity);
};

}  // namespace ui

#endif  // UI_GAMEVIEW_HPP
