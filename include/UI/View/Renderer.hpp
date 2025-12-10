#ifndef UI_RENDERER_HPP
#define UI_RENDERER_HPP

#include <SFML/Graphics.hpp>
#include "Model/GameRenderData.hpp"
#include "UI/View/GameView.hpp"
#include "UI/View/MenuView.hpp"

namespace ui {

/**
 * @class Renderer
 * @brief Centralizes all rendering logic
 * Manages the render cycle: clear, draw, display
 */
class Renderer {
 public:
  Renderer(sf::RenderWindow& window, GameView& gameView, MenuView& menuView, sf::Font& pauseFont);

  void renderMenu();
  void renderGame(const model::GameRenderData& renderData);
  void renderPausedGame(const model::GameRenderData& renderData);

 private:
  sf::RenderWindow& window_;
  GameView& gameView_;
  MenuView& menuView_;
  sf::Font& pauseFont_;

  void drawPauseOverlay();
};

}  // namespace ui

#endif  // UI_RENDERER_HPP
