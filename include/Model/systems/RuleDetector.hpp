#ifndef MODEL_RULEDETECTOR_HPP
#define MODEL_RULEDETECTOR_HPP

#include "Utils/Constants.hpp"
#include "Model/store/Position.hpp"
#include <vector>

namespace model {

class Entity;
class EntityManager;

/**
 * @class RuleDetector
 * @brief Scans the board for TEXT rule patterns and applies them.
 *
 * RuleDetector extracts the rule detection and application logic from
 * EntityManager to follow the Single Responsibility Principle.
 *
 * ## Responsibilities:
 * - Scan board for TEXT_IS blocks
 * - Detect rule patterns (horizontal/vertical)
 * - Apply property rules (e.g., "BABA IS YOU")
 * - Apply transformation rules (e.g., "ROCK IS WALL")
 *
 * ## Rule Patterns:
 * - Horizontal: [TEXT_SUBJECT] [TEXT_IS] [TEXT_PROPERTY]
 * - Vertical: [TEXT_SUBJECT]
 *             [TEXT_IS]
 *             [TEXT_PROPERTY]
 *
 * @note Stateless - all operations take EntityManager as parameter.
 */
class RuleDetector {
public:
  /**
   * @brief Scans the entire board and applies all detected rules.
   * @param entityManager Entity manager to query and modify.
   *
   * Process:
   * 1. Find all TEXT_IS entities
   * 2. Check adjacent positions for TEXT entities
   * 3. Form and apply rules
   */
  void scanAndApplyRules(EntityManager& entityManager);

private:
  /**
   * @brief Processes a single TEXT_IS block to extract rules.
   * @param isBlock The TEXT_IS entity at center of rule.
   * @param entityManager Entity manager for queries.
   */
  void processIsBlock(Entity* isBlock, EntityManager& entityManager);

  /**
   * @brief Applies a property rule (SUBJECT IS PROPERTY).
   * @param subject Entity type to affect (e.g., BABA).
   * @param property Property to add (e.g., YOU).
   * @param entityManager Entity manager to modify.
   */
  void applyPropertyRule(constants::EntityType subject,
                         constants::PropertyType property,
                         EntityManager& entityManager);

  /**
   * @brief Applies a transformation rule (TYPE1 IS TYPE2).
   * @param sourceType Entity type to transform from.
   * @param targetType Entity type to transform to.
   * @param entityManager Entity manager to modify.
   */
  void applyTransformRule(constants::EntityType sourceType,
                          constants::EntityType targetType,
                          EntityManager& entityManager);

  /**
   * @brief Extracts entity type from TEXT entity at position.
   * @param pos Position to check.
   * @param entityManager Entity manager to query.
   * @return Entity type represented by text, or ENTITY_NONE.
   */
  constants::EntityType getSubjectAt(const Position& pos,
                                     const EntityManager& entityManager) const;

  /**
   * @brief Extracts property type from TEXT entity at position.
   * @param pos Position to check.
   * @param entityManager Entity manager to query.
   * @return Property type represented by text, or PROPERTY_NONE.
   */
  constants::PropertyType getPropertyAt(const Position& pos,
                                        const EntityManager& entityManager) const;
};

}  // namespace model

#endif  // MODEL_RULEDETECTOR_HPP
