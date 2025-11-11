#ifndef CONTROLLER_GAMECONTROLLER_HPP
#define CONTROLLER_GAMECONTROLLER_HPP

#include "Model/Entity.hpp"
#include "Model/Board.hpp"

namespace controller
{

  class GameController
  {
  public:
    GameController(model::Entity &entity, model::Board &board)
        : entity_(entity), board_(board) {}

    void onKey(int keyCode);

  private:
    model::Entity &entity_; // reference to the controlled entity
    model::Board &board_;   // reference to the game board
  };

} // namespace controller

#endif // CONTROLLER_GAMECONTROLLER_HPP
