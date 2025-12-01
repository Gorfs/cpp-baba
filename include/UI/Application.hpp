#ifndef UI_APPLICATION_HPP
#define UI_APPLICATION_HPP

#include <SFML/Graphics.hpp>
#include <vector>

#include "Controller/GameController.hpp"
#include "Model/GameManager.hpp"
#include "UI/AssetLoader.hpp"
#include "UI/GameView.hpp"
#include "UI/MenuView.hpp"

namespace ui {

class Application {
 public:
  Application();
  ~Application();
  int run();
  Application(const Application&) = delete;
  Application& operator=(const Application&) = delete;

 private:
  sf::RenderWindow window_;
  model::GameManager gameManager_;
  controller::GameController controller_;
  ui::AssetLoader assets_;
  ui::GameView gameView_;

  // menuView_ doit être déclaré AVANT pauseFont_ pour être détruit APRÈS
  ui::MenuView* menuView_;
  sf::Font pauseFont_;
  bool pauseFontLoaded_;

  void drawPauseOverlay();
  void drawMainMenu();
  void handleMenuEvent(const sf::Event& event);

  // Map an SFML event to controller input (keeps mapping local to UI)
  controller::Input mapEventToInput(const sf::Event& event) const;
};

}  // namespace ui

#endif  // UI_APPLICATION_HPP
