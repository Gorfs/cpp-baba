#ifndef MODEL_INTERACTIONRESOLVER_HPP
#define MODEL_INTERACTIONRESOLVER_HPP

#include "Model/rules/RuleEngine.hpp"

namespace model {

class Entity;
class EntityManager;

/**
 * @class InteractionResolver
 * @brief Resolves interactions between entities on the same tile.
 *
 * InteractionResolver extracts the interaction resolution logic from
 * EntityManager to follow the Single Responsibility Principle.
 *
 * ## Responsibilities:
 * - Process entity-entity interactions (SINK, HOT/MELT, DEFEAT, etc.)
 * - Consult RuleEngine for interaction outcomes
 * - Mark entities for destruction based on interactions
 *
 * ## Interaction Types:
 * - SINK + any → both destroyed
 * - HOT + MELT → MELT destroyed
 * - DEFEAT + YOU → YOU destroyed
 * - LOCK + OPEN → both destroyed
 * - YOU + WIN → victory (handled by GameState)
 *
 * @note Stateless - all operations take EntityManager as parameter.
 */
class InteractionResolver {
public:
  /**
   * @brief Resolves all interactions on the board.
   * @param entityManager Entity manager to query and modify.
   *
   * Process:
   * 1. Iterate all entities
   * 2. For each entity, check interactions with co-located entities
   * 3. Consult RuleEngine for interaction results
   * 4. Mark entities for destruction as needed
   */
  void resolveInteractions(EntityManager& entityManager);

private:
  /**
   * @brief Checks interaction between two specific entities.
   * @param e1 First entity.
   * @param e2 Second entity.
   * @param entityManager Entity manager (for marking destruction).
   * @param engine RuleEngine to consult.
   */
  void checkInteractionBetween(Entity* e1,
                                Entity* e2,
                                EntityManager& entityManager,
                                rules::RuleEngine& engine);
};

}  // namespace model

#endif  // MODEL_INTERACTIONRESOLVER_HPP
