// handles input to move the entity
#ifndef CONTROLLER_GAMECONTROLLER_HPP
#define CONTROLLER_GAMECONTROLLER_HPP

#include "Model/Entity.hpp"

namespace controller {

class GameController {
public:
    explicit GameController(model::Entity& entity) : entity_(entity) {}
    void onKey(int keyCode);

private:
    model::Entity& entity_;
};

} // namespace controller

#endif // CONTROLLER_GAMECONTROLLER_HPP
