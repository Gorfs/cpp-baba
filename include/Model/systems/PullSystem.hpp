#ifndef MODEL_PULLSYSTEM_HPP
#define MODEL_PULLSYSTEM_HPP

#include "Model/store/Entity.hpp"
#include "Model/store/Position.hpp"
#include "Utils/Constants.hpp"
#include "Model/manager/EntityManager.hpp"

namespace model {

/**
 * @brief Attempts to pull entities behind the puller.
 * @param entityManager Entity manager for queries and movement.
 * @param puller Entity performing the pull (typically player).
 * @param dir Direction of puller's movement.
 * @return true if pull succeeded (puller moved and pulled entities along).
 *
 * ## Pull Mechanic:
 * - When entity with YOU moves, check position **opposite** to movement direction
 * - If entities with PULL property are there, move them along with puller
 * - Example: Player at (5,5) moves Right → checks (4,5) for PULL entities
 *
 * ## Algorithm:
 * 1. Calculate pulled position (opposite of movement direction)
 * 2. Find all PULL entities at that position
 * 3. Attempt to move puller first
 * 4. If successful, move pulled entities to puller's old position
 *
 * ## Activation:
 * - Triggered by GameManager when Ctrl modifier is active
 * - Only works for entities with YOU property
 *
 * @note If puller can't move, pull fails (nothing moves).
 */
bool tryPull(EntityManager& entityManager, Entity* puller, constants::Direction dir);

}  // namespace model

#endif  // MODEL_PULLSYSTEM_HPP
