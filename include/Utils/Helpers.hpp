#ifndef UTILS_HELPERS_HPP
#define UTILS_HELPERS_HPP
#include "Model/Position.hpp"
#include "Utils/Constants.hpp"

namespace utils{

enum class InteractionResult {
  NOTHING,
  KILL_FIRST,
  KILL_SECOND,
  KILL_BOTH,
  WIN
};

/*
    * @brief Calculate the next position based on a starting position and a direction.
    *
    * @param startingPosition The current position of the entity.
    * @param direction The direction in which to move.
    * @return The new position after moving in the specified direction.
    */
model::Position calculateNextPosition(model::Position startingPosition, constants::Direction direction);

/**
 * @brief Determines the result of an interaction between two property types.
 * 
 * @param p1 The property of the first entity (the one "acting" or being checked).
 * @param p2 The property of the second entity (the one being overlapped).
 * @return The result of the interaction (e.g., KILL_FIRST, KILL_BOTH).
 */
InteractionResult determineInteraction(constants::PropertyType p1, constants::PropertyType p2);

}

#endif // UTILS_HELPERS_HPP