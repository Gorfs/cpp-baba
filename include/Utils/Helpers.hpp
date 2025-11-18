#ifndef UTILS_HELPERS_HPP
#define UTILS_HELPERS_HPP
#include "Model/Position.hpp"
#include "Utils/Constants.hpp"

namespace utils{

/*
    * @brief Calculate the next position based on a starting position and a direction.
    *
    * @param startingPosition The current position of the entity.
    * @param direction The direction in which to move.
    * @return The new position after moving in the specified direction.
    */
model::Position calculateNextPosition(model::Position startingPosition, constants::Direction direction);

}

#endif // UTILS_HELPERS_HPP