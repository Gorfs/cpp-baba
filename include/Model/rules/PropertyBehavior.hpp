#ifndef RULES_PROPERTY_BEHAVIOR_HPP
#define RULES_PROPERTY_BEHAVIOR_HPP

#include "Model/store/Position.hpp"
#include "Utils/Constants.hpp"


namespace model {
class EntityManager;
}

namespace rules {

enum InteractionResult {
  INTERACTION_NOTHING,
  INTERACTION_BLOCK,
  INTERACTION_KILL_FIRST,
  INTERACTION_KILL_SECOND,
  INTERACTION_KILL_BOTH,
  INTERACTION_WIN
};

struct InteractionContext {
  model::Position posA;
  model::Position posB;
  bool moverHasOpen = false;
  model::EntityManager* entityManager;
};

class PropertyBehavior {
public:
  virtual ~PropertyBehavior() = default;

  // Called before movement into a tile containing this property
  virtual bool canEnter(const InteractionContext& /*ctx*/) const { return true; }

  // Override for special interactions; set handled = true if you return a
  // meaningful result, or false to let RuleEngine fall back to the table.
  virtual InteractionResult onInteract(constants::PropertyType /*self*/,
                                       constants::PropertyType /*other*/,
                                       const InteractionContext& /*ctx*/,
                                       bool& handled) const {
    handled = false;
    return INTERACTION_NOTHING;
  }
};

} // namespace rules

#endif // RULES_PROPERTY_BEHAVIOR_HPP