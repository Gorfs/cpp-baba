#ifndef UI_RENDERER_HPP
#define UI_RENDERER_HPP

#include <SFML/Graphics.hpp>
#include "Model/GameRenderData.hpp"
#include "UI/View/GameView.hpp"
#include "UI/View/MenuView.hpp"
#include "UI/View/VictoryView.hpp"
#include "UI/View/SettingsView.hpp"

namespace ui {

/**
 * @class Renderer
 * @brief Coordinates rendering pipeline for different game states.
 *
 * Renderer acts as a Facade pattern, simplifying rendering by:
 * - Delegating to appropriate View based on game state
 * - Handling SFML window lifecycle (clear, display)
 * - Drawing state-specific overlays (pause screen)
 *
 * ## Rendering Modes:
 * - **Menu**: MenuView rendering
 * - **Playing**: GameView rendering
 * - **Paused**: GameView + semi-transparent pause overlay
 *
 * ## Render Cycle:
 * 1. window.clear() - Clear previous frame
 * 2. View rendering - Draw game/menu content
 * 3. Overlay (if paused) - Draw pause text
 * 4. window.display() - Swap buffers
 *
 * ## Dependencies:
 * - Non-owning references to window, views, and font
 * - All references must remain valid
 */
class Renderer {
 public:
  /**
   * @brief Constructs Renderer with required dependencies.
   * @param window SFML window.
   * @param gameView View for gameplay rendering.
   * @param menuView View for menu rendering.
   * @param victoryView View for victory screen rendering.
   * @param settingsView View for settings screen rendering.
   * @param pauseFont Font for pause overlay text.
   */
  Renderer(sf::RenderWindow& window, GameView& gameView, MenuView& menuView, VictoryView& victoryView, SettingsView& settingsView, sf::Font& pauseFont);

  // Rule of Three: Disable copying (contains multiple reference members)
  Renderer(const Renderer&) = delete;
  Renderer& operator=(const Renderer&) = delete;

  /**
   * @brief Renders menu screen.
   * Clears, draws MenuView, displays.
   */
  void renderMenu();

  /**
   * @brief Renders active gameplay.
   * @param renderData Entity and board data from Model.
   * Clears, draws GameView, displays.
   */
  void renderGame(const model::GameRenderData& renderData);

  /**
   * @brief Renders paused gameplay with overlay.
   * @param renderData Entity and board data.
   * Clears, draws GameView, draws pause overlay, displays.
   */
  void renderPausedGame(const model::GameRenderData& renderData);

  /**
   * @brief Renders victory screen.
   * Clears, draws VictoryView, displays.
   */
  void renderVictory();

  /**
   * @brief Renders settings screen.
   * Clears, draws SettingsView, displays.
   */
  void renderSettings();

 private:
  sf::RenderWindow& window_;  ///< Render target
  GameView& gameView_;        ///< Gameplay view
  MenuView& menuView_;        ///< Menu view
  VictoryView& victoryView_;  ///< Victory screen view
  SettingsView& settingsView_; ///< Settings screen view
  sf::Font& pauseFont_;       ///< Font for pause overlay

  /**
   * @brief Draws semi-transparent pause overlay with text.
   */
  void drawPauseOverlay();
};

}  // namespace ui

#endif  // UI_RENDERER_HPP
