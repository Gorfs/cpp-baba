#ifndef RULES_PROPERTY_BEHAVIOR_HPP
#define RULES_PROPERTY_BEHAVIOR_HPP

#include "Model/store/Position.hpp"
#include "Utils/Constants.hpp"


namespace model {
class EntityManager;
}

namespace rules {

/**
 * @enum InteractionResult
 * @brief Outcome of an entity-entity interaction.
 *
 * Used by PropertyBehavior and RuleEngine to determine what happens
 * when two entities with specific properties occupy the same tile or
 * attempt to move onto each other.
 */
enum InteractionResult {
  INTERACTION_NOTHING,      ///< No effect
  INTERACTION_BLOCK,        ///< Movement blocked (e.g., STOP property)
  INTERACTION_KILL_FIRST,   ///< First entity destroyed
  INTERACTION_KILL_SECOND,  ///< Second entity destroyed
  INTERACTION_KILL_BOTH,    ///< Both entities destroyed (e.g., SINK)
  INTERACTION_WIN           ///< Triggers win condition
};

/**
 * @struct InteractionContext
 * @brief Context information for interaction resolution.
 *
 * Passed to PropertyBehavior methods to provide spatial and
 * behavioral context for making interaction decisions.
 */
struct InteractionContext {
  model::Position posA;              ///< Position of first entity
  model::Position posB;              ///< Position of second entity/target
  bool moverHasOpen = false;         ///< True if moving entity has OPEN property
  model::EntityManager* entityManager; ///< Non-owning pointer for queries
};

/**
 * @class PropertyBehavior
 * @brief Abstract base class for property-specific game logic.
 *
 * PropertyBehavior implements the Strategy pattern, allowing each property
 * type (STOP, LOCK, SINK, etc.) to define custom interaction logic.
 *
 * ## Design Pattern:
 * - Strategy pattern for behavior customization
 * - Polymorphic dispatch via virtual functions
 * - Registered with RuleEngine at startup
 *
 * ## Lifecycle:
 * - Concrete behaviors instantiated as static globals (see Behaviors.cpp)
 * - Registered with RuleEngine during initialization
 * - Never destroyed (static lifetime)
 *
 * ## Thread Safety:
 * - const methods, no mutable state → thread-safe for reads
 * - Assumes single-threaded game loop
 *
 * ## Implementing Custom Behaviors:
 * 1. Derive from PropertyBehavior
 * 2. Override canEnter() for blocking logic
 * 3. Override onInteract() for pairwise interactions
 * 4. Register with RuleEngine
 */
class PropertyBehavior {
public:
  virtual ~PropertyBehavior() = default;

  /**
   * @brief Determines if an entity can enter a tile with this property.
   * @param ctx Interaction context (positions, mover properties, etc.).
   * @return false to block movement, true to allow.
   *
   * Called before movement resolution. Examples:
   * - STOP: always returns false (blocks all movement)
   * - LOCK: returns false unless mover has OPEN property
   *
   * @note Does NOT handle lethal interactions (use onInteract for that).
   */
  virtual bool canEnter(const InteractionContext& ctx) const { return true; }

  /**
   * @brief Handles pairwise interaction between properties.
   * @param self This property type.
   * @param other The other entity's property.
   * @param ctx Interaction context.
   * @param[out] handled Set to true if this method returns a meaningful result.
   * @return InteractionResult if handled, else INTERACTION_NOTHING.
   *
   * Called during EntityManager::resolveInteractions(). Examples:
   * - SINK + any → INTERACTION_KILL_BOTH
   * - HOT + MELT → INTERACTION_KILL_SECOND
   * - DEFEAT + YOU → INTERACTION_KILL_SECOND
   *
   * @note Set `handled = true` to prevent fallback to RuleEngine table lookup.
   */
  virtual InteractionResult onInteract(constants::PropertyType self,
                                       constants::PropertyType other,
                                       const InteractionContext& ctx,
                                       bool& handled) const {
    handled = false;
    return INTERACTION_NOTHING;
  }
};

} // namespace rules

#endif // RULES_PROPERTY_BEHAVIOR_HPP
