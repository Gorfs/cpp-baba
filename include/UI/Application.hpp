#ifndef UI_APPLICATION_HPP
#define UI_APPLICATION_HPP

#include <SFML/Graphics.hpp>

#include "Controller/GameController.hpp"
#include "Model/Board.hpp"
#include "UI/AssetParser.hpp"

namespace ui {

class Application {
 public:
  Application();
  int run();

 private:
  sf::RenderWindow window_;
  model::Board board_;
  controller::GameController controller_;
  ui::AssetParser assets_;

  void drawEntities();
  void selectControlledEntity();
};

}  // namespace ui

#endif  // UI_APPLICATION_HPP
