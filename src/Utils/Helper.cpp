#include "Utils/Helpers.hpp"
namespace utils {

model::Position calculateNextPosition(model::Position startingPosition, constants::Direction direction) {
  model::Position nextPos = startingPosition;
  switch (direction) {
    case constants::Direction::Left:
      nextPos.setX(nextPos.x() - 1);
      break;
    case constants::Direction::Right:
      nextPos.setX(nextPos.x() + 1);
      break;
    case constants::Direction::Up:
      nextPos.setY(nextPos.y() - 1);
      break;
    case constants::Direction::Down:
      nextPos.setY(nextPos.y() + 1);
      break;
  }
  return nextPos;
}


}  // namespace utils