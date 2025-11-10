// main UI application
#ifndef UI_APPLICATION_HPP
#define UI_APPLICATION_HPP

#include <SFML/Graphics.hpp>
#include "Model/Entity.hpp"
#include "Controller/GameController.hpp"

namespace ui {

class Application {
public:
    Application();
    int run();

private:
    sf::RenderWindow window_;
    model::Entity entity_;
    controller::GameController controller_;
};

} // namespace ui

#endif // UI_APPLICATION_HPP
