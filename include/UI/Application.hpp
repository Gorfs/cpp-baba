#ifndef UI_APPLICATION_HPP
#define UI_APPLICATION_HPP

#include <SFML/Graphics.hpp>

#include "Controller/GameController.hpp"
#include "Model/Board.hpp"
#include "Model/GameState.hpp"
#include "UI/AssetParser.hpp"
#include "UI/GameView.hpp"

namespace ui {

class Application {
 public:
  Application();
  int run();

 private:
  sf::RenderWindow window_;
  model::Board board_;
  model::GameState game_state_;
  controller::GameController controller_;
  ui::AssetParser assets_;
  ui::GameView gameView_;

  sf::Font pauseFont_;
  bool pauseFontLoaded_;

  void drawPauseOverlay();
  void selectControlledEntity();
  void setupLevel();
};

}  // namespace ui

#endif  // UI_APPLICATION_HPP
