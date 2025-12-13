#ifndef MODEL_PUSHSYSTEM_HPP
#define MODEL_PUSHSYSTEM_HPP

#include "Model/store/Entity.hpp"
#include "Model/store/Position.hpp"
#include "Model/manager/EntityManager.hpp"
#include "Utils/Constants.hpp"

namespace model {

/**
 * @class PushSystem
 * @brief Stateless utility for resolving push mechanics.
 *
 * PushSystem handles the "PUSH" property behavior:
 * - Entities with PUSH can be pushed by moving entities
 * - Push chains are resolved recursively (pushing a pushable into another pushable)
 * - Push is blocked if chain ends with non-pushable obstacle or board edge
 *
 * ## Algorithm:
 * 1. Check if target tile has PUSH entities
 * 2. Recursively validate entire push chain (canChainPush)
 * 3. If valid, move first pushable (recursive movement handled by EntityManager)
 *
 * ## Blocking Conditions:
 * - Chain hits board edge
 * - Chain hits STOP entity
 * - Chain hits LOCK entity (without OPEN on pusher)
 *
 * ## Design:
 * - Static methods only (no state)
 * - Works in conjunction with RuleEngine for blocking checks
 * - Separates push validation (canChainPush) from execution (tryPush)
 */
class PushSystem {
 public:

  /**
   * @brief Attempts to push an entity at target position.
   * @param entityManager Entity manager for queries and movement.
   * @param pusher Entity initiating the push.
   * @param dir Direction of push.
   * @return true if push succeeded or no pushable at target, false if blocked.
   *
   * Execution flow:
   * 1. Calculate target position
   * 2. Validate bounds and blocking properties (STOP, LOCK)
   * 3. Check for PUSH entities at target
   * 4. If present, validate push chain
   * 5. Execute push if valid
   *
   * @note Returns true even if no pushable at target (movement allowed).
   * @note Does NOT move the pusher itself (caller's responsibility).
   */
  static bool tryPush(EntityManager& entityManager, Entity* pusher, constants::Direction dir);

 private:
  /**
   * @brief Validates if a push chain can be completed.
   * @param entityManager For spatial queries.
   * @param firstPos Starting position of chain.
   * @param dir Direction of push.
   * @return true if entire chain can be pushed.
   *
   * Iteratively checks each position in the chain until finding:
   * - Empty space (success)
   * - Board edge (failure)
   * - Non-pushable obstacle (failure)
   */
  static bool canChainPush(const EntityManager& entityManager, const Position& firstPos, constants::Direction dir);
};

}  // namespace model

#endif  // MODEL_PUSHSYSTEM_HPP
