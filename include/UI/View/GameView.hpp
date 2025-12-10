#ifndef VIEW_GAMEVIEW_HPP
#define VIEW_GAMEVIEW_HPP

#include <SFML/Graphics.hpp>

#include "UI/Assets/AssetLoader.hpp"
#include "Model/GameRenderData.hpp"

namespace ui {

class GameView {
 public:
  GameView(sf::RenderWindow& window, ui::AssetLoader* assets = nullptr);

  void render(const model::GameRenderData& renderData);

  void renderBackground(sf::Texture& backgroundTexture,
                        const std::pair<int, int>& boardSize);

 private:
  sf::RenderWindow& window_;
  ui::AssetLoader* assets_{nullptr};

  void drawEntity(const model::EntityRenderInfo& entityInfo);
};

}  // namespace ui

#endif
