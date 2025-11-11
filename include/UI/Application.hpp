#ifndef UI_APPLICATION_HPP
#define UI_APPLICATION_HPP

#include <SFML/Graphics.hpp>
#include "Model/Board.hpp"
#include "Model/Entity.hpp"
#include "Controller/GameController.hpp"
#include "View/GameView.hpp"
#include "UI/AssetParser.hpp"

namespace ui
{

  class Application
  {
  public:
    Application();
    int run();

  private:
    sf::RenderWindow window_;
    model::Board board_;
    model::Entity *playerEntity_;
    controller::GameController controller_;
    view::GameView view_;
    ui::AssetParser assets_;
  };

} // namespace ui

#endif // UI_APPLICATION_HPP
