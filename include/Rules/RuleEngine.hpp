#ifndef RULES_RULE_ENGINE_HPP
#define RULES_RULE_ENGINE_HPP

#include <vector>
#include "Utils/Constants.hpp"
#include "Rules/PropertyBehavior.hpp"

namespace rules {

class RuleEngine {
 public:
  RuleEngine();

  void registerBehavior(constants::PropertyType type, PropertyBehavior *behavior);

  void setInteraction(constants::PropertyType a,
                      constants::PropertyType b,
                      InteractionResult result,
                      bool symmetric);

  InteractionResult resolve(constants::PropertyType a,
                            constants::PropertyType b,
                            const InteractionContext &ctx) const;

  bool canEnter(constants::PropertyType tileProp,
                const InteractionContext &ctx) const;

 private:
  PropertyBehavior *behaviors_[constants::PROPERTY_NONE];
  InteractionResult interactions_[constants::PROPERTY_NONE][constants::PROPERTY_NONE];

  InteractionResult flip(InteractionResult r) const;
};

RuleEngine &getGlobalRuleEngine();

} // namespace rules

#endif // RULES_RULE_ENGINE_HPP
