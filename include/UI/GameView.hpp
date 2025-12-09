#ifndef VIEW_GAMEVIEW_HPP
#define VIEW_GAMEVIEW_HPP

#include <SFML/Graphics.hpp>

#include "../Model/store/Board.hpp"
#include "../Model/store/Entity.hpp"
#include "UI/AssetLoader.hpp"
#include "../Model/manager/GameManager.hpp"

namespace ui {

class GameView {
 public:
  GameView(sf::RenderWindow& window, ui::AssetLoader* assets = nullptr);

  void render(const model::GameManager& gameManager);

  void clear();

  void display();

  void renderBackground(sf::Texture& backgroundTexture,
                        const std::pair<int, int>& boardSize);

 private:
  sf::RenderWindow& window_;
  ui::AssetLoader* assets_{nullptr};

  void drawEntity(const model::Entity* entity);
};

}  // namespace ui

#endif
