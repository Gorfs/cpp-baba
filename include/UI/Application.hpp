#ifndef UI_APPLICATION_HPP
#define UI_APPLICATION_HPP

#include <SFML/Graphics.hpp>

#include "Controller/GameController.hpp"
#include "../Model/manager/GameManager.hpp"
#include "../Model/IGameObserver.hpp"
#include "UI/Assets/AssetLoader.hpp"
#include "UI/View/GameView.hpp"
#include "UI/View/MenuView.hpp"
#include "UI/View/VictoryView.hpp"
#include "UI/View/SettingsView.hpp"
#include "UI/View/Renderer.hpp"
#include "UI/Input/InputMapper.hpp"

namespace ui {

/**
 * @class Application
 * @brief Main application class implementing the MVC pattern and Observer pattern.
 *
 * Application is the top-level coordinator that:
 * - Manages the SFML window and main loop
 * - Owns all major subsystems (Model, View, Controller)
 * - Implements IGameObserver to react to game state changes
 * - Orchestrates the game loop (events, update, render)
 *
 * ## Architecture (MVC + Observer):
 * - **Model**: GameManager (game logic, entities, rules)
 * - **View**: GameView, MenuView, Renderer (rendering)
 * - **Controller**: GameController (input processing)
 * - **Observer**: Application observes GameManager for state changes
 *
 * ## Initialization Order (Critical):
 * 1. window_ (SFML window)
 * 2. gameManager_ (model, loads first level)
 * 3. controller_ (needs gameManager_ reference)
 * 4. assets_ (loads textures/sprites)
 * 5. pauseFont_ (needed by menuView_)
 * 6. gameView_, menuView_ (views)
 * 7. renderer_ (needs views + font)
 * 8. Register as observer
 *
 * @warning Member initialization order matters! Reordering can cause
 *          crashes due to reference invalidation.
 *
 * ## Game Loop:
 * @code
 * while (running) {
 *   handleEvents();  // Process input via InputMapper → GameController
 *   update();        // Check win condition, load next level
 *   render();        // Delegate to Renderer based on game state
 * }
 * @endcode
 *
 * ## Resource Management:
 * - Owns all major objects (by value, not pointers)
 * - Non-copyable (SFML window not copyable)
 * - Destructor unregisters observer automatically
 *
 * ## Threading:
 * - Single-threaded design (SFML requirement)
 * - All methods called from main thread only
 */
class Application : public model::IGameObserver {
public:
  /**
   * @brief Initializes application and all subsystems.
   *
   * Performs:
   * - Window creation
   * - Asset loading (textures, fonts)
   * - First level load
   * - Observer registration
   *
   * @throws std::runtime_error if assets fail to load.
   */
  Application();

  /**
   * @brief Cleans up and unregisters observer.
   */
  ~Application();

  /**
   * @brief Main game loop.
   * @return Exit code (0 for normal termination).
   *
   * Runs until window closed or quit state reached.
   */
  int run();

  /**
   * @brief Deleted copy operations (non-copyable due to SFML window).
   */
  Application(const Application &) = delete;
  Application &operator=(const Application &) = delete;

  /**
   * @brief Observer callback for game state changes.
   * @note Currently empty (rendering triggered by main loop, not observer).
   */
  void onGameStateChanged() override;

private:
  /**
   * @brief Processes SFML events (input, window close).
   */
  void handleEvents();

  /**
   * @brief Handles menu-specific events (navigation, selection).
   * @param event SFML event to process.
   */
  void handleMenuEvent(const sf::Event &event);

  /**
   * @brief Handles victory screen events (navigation, selection).
   * @param event SFML event to process.
   */
  void handleVictoryEvent(const sf::Event &event);

  /**
   * @brief Handles settings screen events (navigation, selection).
   * @param event SFML event to process.
   */
  void handleSettingsEvent(const sf::Event &event);

  /**
   * @brief Updates game logic (win condition, level transition).
   */
  void update();

  /**
   * @brief Renders the current state of the application.
   */
  void render();

  sf::RenderWindow window_;              ///< SFML window
  model::GameManager gameManager_;       ///< Game logic (Model)
  controller::GameController controller_; ///< Input processor (Controller)
  ui::AssetLoader assets_;               ///< Texture/sprite loader
  sf::Font pauseFont_;                   ///< Font for pause overlay (must precede views)
  ui::GameView gameView_;                ///< Gameplay rendering (View)
  ui::MenuView menuView_;                ///< Menu rendering (View)
  ui::VictoryView victoryView_;          ///< Victory screen rendering (View)
  ui::SettingsView settingsView_;        ///< Settings screen rendering (View)
  ui::Renderer renderer_;                ///< Render coordinator
  bool isBackgroundEnabled_;             ///< UI Setting: Background visibility
};

} // namespace ui

#endif // UI_APPLICATION_HPP
