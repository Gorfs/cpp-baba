#ifndef UI_APPLICATION_HPP
#define UI_APPLICATION_HPP

#include <SFML/Graphics.hpp>

#include "Controller/GameController.hpp"
#include "Model/Board.hpp"
#include "Model/GameState.hpp"
#include "UI/AssetLoader.hpp"
#include "UI/GameView.hpp"

namespace ui {

class Application {
 public:
  Application();
  int run();
  Application(const Application&) = delete;
  Application& operator=(const Application&) = delete;

 private:
  sf::RenderWindow window_;
  model::Board board_;
  model::GameState game_state_;
  controller::GameController controller_;
  ui::AssetLoader assets_;
  ui::GameView gameView_;

  sf::Font pauseFont_;
  bool pauseFontLoaded_;

  std::size_t currentLevelIndex_;
  static constexpr const char* LEVELS_FILE = "levels/level1.json";

  void drawPauseOverlay();
  void selectControlledEntity();

  void loadLevelAtIndex(std::size_t idx);
  void loadNextLevel();
};

}  // namespace ui

#endif  // UI_APPLICATION_HPP
