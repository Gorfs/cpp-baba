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

InteractionResult determineInteraction(constants::PropertyType p1, constants::PropertyType p2) {
  using constants::PropertyType;
  
  if (p1 == PropertyType::SINK || p2 == PropertyType::SINK) {
    return InteractionResult::KILL_BOTH;
  }

  if (p1 == PropertyType::MELT && p2 == PropertyType::HOT) {
    return InteractionResult::KILL_FIRST;
  }
  if (p2 == PropertyType::MELT && p1 == PropertyType::HOT) {
    return InteractionResult::KILL_SECOND;
  }

  if ((p1 == PropertyType::YOU && p2 == PropertyType::WIN) || 
      (p2 == PropertyType::YOU && p1 == PropertyType::WIN)) {
    return InteractionResult::WIN;
  }

  if ((p1 == PropertyType::LOCK && p2 == PropertyType::OPEN) || (p1 == PropertyType::LOCK && p2 == PropertyType::OPEN)) {
    return InteractionResult::KILL_BOTH;
  }

  if ((p1 == PropertyType::DEFEAT && p2 == PropertyType::YOU) ||
      (p2 == PropertyType::DEFEAT && p1 == PropertyType::YOU)) {
    return InteractionResult::KILL_SECOND;
  }

  return InteractionResult::NOTHING;
}

}  // namespace utils