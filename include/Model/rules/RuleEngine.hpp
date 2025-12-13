#ifndef RULES_RULE_ENGINE_HPP
#define RULES_RULE_ENGINE_HPP

#include <vector>
#include "Utils/Constants.hpp"
#include "Model/rules/PropertyBehavior.hpp"

namespace rules {

/**
 * @class RuleEngine
 * @brief Central registry for property behaviors and interaction rules.
 *
 * RuleEngine implements the Strategy pattern and provides:
 * - Registration of PropertyBehavior implementations
 * - Lookup of interaction results between property types
 * - Dispatch to custom behavior logic (canEnter, onInteract)
 *
 * ## Architecture:
 * - **Behaviors array**: maps PropertyType enum → PropertyBehavior*
 * - **Interactions table**: 2D array of PropertyType × PropertyType → InteractionResult
 *
 * ## Initialization:
 * - Global instance created at startup (see getGlobalRuleEngine())
 * - Behaviors registered in Behaviors.cpp static initialization
 * - Interaction table populated during registration
 *
 * ## Lookup Hierarchy:
 * 1. Query custom behavior (via registered PropertyBehavior*)
 * 2. Fall back to interaction table if behavior doesn't handle
 *
 * ## Memory:
 * - Fixed-size arrays (PROPERTY_NONE × PROPERTY_NONE)
 * - Non-owning pointers to behaviors (static lifetime)
 * - No dynamic allocation after initialization
 *
 * ## Thread Safety:
 * - Read-only after initialization → thread-safe
 * - Do NOT call registerBehavior() after game loop starts
 */
class RuleEngine {
public:
  /**
   * @brief Initializes engine with empty behavior/interaction tables.
   */
  RuleEngine();

  /**
   * @brief Registers a behavior implementation for a property type.
   * @param type Property type (e.g., STOP, LOCK, SINK).
   * @param behavior Non-owning pointer to behavior implementation.
   * @warning Must be called before game loop; not thread-safe.
   * @note Behavior pointer must remain valid for engine lifetime (use static).
   */
  void registerBehavior(constants::PropertyType type, PropertyBehavior* behavior);

  /**
   * @brief Defines an interaction result between two property types.
   * @param a First property type.
   * @param b Second property type.
   * @param result What happens when they interact.
   * @param symmetric If true, also sets interactions[b][a] = result.
   *
   * Example: setInteraction(HOT, MELT, INTERACTION_KILL_SECOND, false)
   */
  void setInteraction(constants::PropertyType a, constants::PropertyType b, InteractionResult result, bool symmetric);

  /**
   * @brief Resolves interaction between two properties.
   * @param a First property.
   * @param b Second property.
   * @param ctx Interaction context.
   * @return InteractionResult (NOTHING, BLOCK, KILL_*, WIN).
   *
   * Resolution order:
   * 1. Ask behavior for 'a' via onInteract()
   * 2. If not handled, ask behavior for 'b'
   * 3. If still not handled, lookup interactions[a][b] table
   */
  InteractionResult resolve(constants::PropertyType a,
                            constants::PropertyType b,
                            const InteractionContext& ctx) const;

  /**
   * @brief Checks if movement is allowed onto a tile with this property.
   * @param tileProp Property of the target tile.
   * @param ctx Context for decision.
   * @return false if blocked (e.g., STOP), true if allowed.
   */
  bool canEnter(constants::PropertyType tileProp,
                const InteractionContext& ctx) const;

private:
  /// Non-owning pointers to behavior implementations (indexed by PropertyType)
  PropertyBehavior* behaviors_[constants::PROPERTY_NONE];

  /// Interaction lookup table [PropertyType A][PropertyType B] → InteractionResult
  InteractionResult interactions_[constants::PROPERTY_NONE][
    constants::PROPERTY_NONE];

  /**
   * @brief Flips perspective-dependent interaction results.
   * @param r Result from A's perspective.
   * @return Result from B's perspective.
   * Example: KILL_FIRST → KILL_SECOND
   */
  InteractionResult flip(InteractionResult r) const;
};

/**
 * @brief Access to the global RuleEngine singleton.
 * @return Reference to static RuleEngine instance.
 * @note Initialized on first call (thread-safe in C++11+).
 */
RuleEngine& getGlobalRuleEngine();

} // namespace rules

#endif // RULES_RULE_ENGINE_HPP
