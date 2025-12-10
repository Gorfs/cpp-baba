#ifndef UTILS_HELPERS_HPP
#define UTILS_HELPERS_HPP
#include "Model/store/Position.hpp"
#include "Utils/Constants.hpp"

namespace utils{

/**
 * @enum InteractionResult
 * @brief Legacy interaction enum (deprecated - use rules::InteractionResult).
 * @deprecated Use rules::InteractionResult from PropertyBehavior.hpp instead.
 */
enum class InteractionResult {
  NOTHING,
  KILL_FIRST,
  KILL_SECOND,
  KILL_BOTH,
  WIN
};

/**
 * @brief Calculates the next position when moving in a direction.
 * @param startingPosition Current grid position.
 * @param direction Movement direction (Left/Right/Up/Down).
 * @return New position after one step in the given direction.
 *
 * ## Coordinate System:
 * - Left: x - 1
 * - Right: x + 1
 * - Up: y - 1 (top-down grid)
 * - Down: y + 1
 *
 * @note Does NOT validate bounds. Caller must check with Board::isInBounds().
 */
model::Position calculateNextPosition(model::Position startingPosition, constants::Direction direction);

} // namespace utils

#endif // UTILS_HELPERS_HPP
