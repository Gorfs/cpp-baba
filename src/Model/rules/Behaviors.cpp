#include "Model/rules/RuleEngine.hpp"
#include "Model/manager/EntityManager.hpp"

namespace rules {

class StopBehavior : public PropertyBehavior {
public:
  virtual bool canEnter(const InteractionContext& /*ctx*/) const {
    return false;
  }
};

class LockBehavior : public PropertyBehavior {
public:
  virtual InteractionResult onInteract(constants::PropertyType /*self*/,
                                       constants::PropertyType other,
                                       const InteractionContext& /*ctx*/,
                                       bool& handled) const {
    if (other == constants::OPEN) {
      handled = true;
      return INTERACTION_KILL_BOTH;
    }
    handled = false;
    return INTERACTION_NOTHING;
  }

  virtual bool canEnter(const InteractionContext& ctx) const {
    for (model::Entity* e : ctx.entityManager->getEntitiesAt(ctx.posA)) {
      if (e && e->hasProperty(constants::PropertyType::OPEN)) {
        return true;
      }
    }
    return false;
  }
};

class OpenBehavior : public PropertyBehavior {
public:
  virtual InteractionResult onInteract(constants::PropertyType /*self*/,
                                       constants::PropertyType other,
                                       const InteractionContext& /*ctx*/,
                                       bool& handled) const {
    if (other == constants::LOCK) {
      handled = true;
      // Treat as kill both instead of a separate consume_pair result
      return INTERACTION_KILL_BOTH;
    }
    handled = false;
    return INTERACTION_NOTHING;
  }
};

class DefeatBehavior : public PropertyBehavior {
public:
  virtual InteractionResult onInteract(constants::PropertyType /*self*/,
                                       constants::PropertyType other,
                                       const InteractionContext& /*ctx*/,
                                       bool& handled) const {
    if (other == constants::YOU) {
      handled = true;
      return INTERACTION_KILL_SECOND;
    }
    handled = false;
    return INTERACTION_NOTHING;
  }
};

class SinkBehavior : public PropertyBehavior {
public:
  virtual InteractionResult onInteract(constants::PropertyType /*self*/,
                                       constants::PropertyType /*other*/,
                                       const InteractionContext& /*ctx*/,
                                       bool& handled) const {
    handled = true;
    return INTERACTION_KILL_BOTH;
  }
};

class HotBehavior : public PropertyBehavior {
public:
  virtual InteractionResult onInteract(constants::PropertyType self,
                                       constants::PropertyType other,
                                       const InteractionContext& /*ctx*/,
                                       bool& handled) const {
    if (self == constants::HOT && other == constants::MELT) {
      handled = true;
      return INTERACTION_KILL_SECOND;
    }
    if (self == constants::MELT && other == constants::HOT) {
      handled = true;
      return INTERACTION_KILL_FIRST;
    }
    handled = false;
    return INTERACTION_NOTHING;
  }
};

static StopBehavior g_stopBehavior;
static LockBehavior g_lockBehavior;
static OpenBehavior g_openBehavior;
static DefeatBehavior g_defeatBehavior;
static SinkBehavior g_sinkBehavior;
static HotBehavior g_hotBehavior;

RuleEngine gRuleEngine;

static void initRuleEngineOnce() {
  static bool initialized = false;
  if (initialized) return;
  initialized = true;

  gRuleEngine.registerBehavior(constants::STOP, &g_stopBehavior);
  gRuleEngine.registerBehavior(constants::LOCK, &g_lockBehavior);
  gRuleEngine.registerBehavior(constants::OPEN, &g_openBehavior);
  gRuleEngine.registerBehavior(constants::DEFEAT, &g_defeatBehavior);
  gRuleEngine.registerBehavior(constants::SINK, &g_sinkBehavior);
  gRuleEngine.registerBehavior(constants::HOT, &g_hotBehavior);

  gRuleEngine.setInteraction(constants::YOU,
                             constants::WIN,
                             INTERACTION_WIN,
                             true);
}

} // namespace rules

// Expose an access function for other modules
namespace rules {

RuleEngine& getGlobalRuleEngine() {
  initRuleEngineOnce();
  return gRuleEngine;
}

} // namespace rules