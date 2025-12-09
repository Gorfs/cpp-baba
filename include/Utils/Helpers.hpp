#ifndef UTILS_HELPERS_HPP
#define UTILS_HELPERS_HPP
#include "../Model/store/Position.hpp"
#include "Utils/Constants.hpp"

namespace utils{

enum class InteractionResult {
  NOTHING,
  KILL_FIRST,
  KILL_SECOND,
  KILL_BOTH,
  WIN
};

model::Position calculateNextPosition(model::Position startingPosition, constants::Direction direction);

} // namespace utils

#endif // UTILS_HELPERS_HPP