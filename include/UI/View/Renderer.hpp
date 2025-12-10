#ifndef UI_RENDERER_HPP
#define UI_RENDERER_HPP

#include <SFML/Graphics.hpp>
#include "Model/manager/GameManager.hpp"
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
  void renderGame(const model::GameManager& gameManager);
  void renderPausedGame(const model::GameManager& gameManager);

 private:
  sf::RenderWindow& window_;
  GameView& gameView_;
  MenuView& menuView_;
  sf::Font& pauseFont_;

  void drawPauseOverlay();
};

}  // namespace ui

#endif  // UI_RENDERER_HPP
