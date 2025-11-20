#ifndef MODEL_PUSHSYSTEM_HPP
#define MODEL_PUSHSYSTEM_HPP

#include "Model/Board.hpp"
#include "Model/Entity.hpp"
#include "Utils/Constants.hpp"

namespace model {

class PushSystem {
 public:
  /**
   * @brief Attempts to push entities in the given direction.
   * 
   * @param board The game board.
   * @param pusher The entity initiating the push.
   * @param dir The direction of the push.
   * @return true if the push was successful (or nothing to push), false if blocked.
   */
  static bool tryPush(Board& board, Entity* pusher, constants::Direction dir);

 private:
  static bool canChainPush(const Board& board, const Position& firstPos, constants::Direction dir);
};

}  // namespace model

#endif  // MODEL_PUSHSYSTEM_HPP
