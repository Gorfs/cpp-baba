#ifndef MODEL_ENTITY_REGISTRY_HPP
#define MODEL_ENTITY_REGISTRY_HPP

#include <string>
#include <vector>

#include "Utils/Constants.hpp"

namespace model {

/**
 * @struct ModelEntityDefinition
 * @brief Maps entity types to JSON identifiers for level loading.
 *
 * Used by LevelLoader to convert JSON string names (e.g., "BABA", "TEXT_WALL")
 * to internal EntityType enum values.
 */
struct ModelEntityDefinition {
  constants::EntityType type;  ///< Internal enum value
  const char* jsonId;          ///< String identifier in JSON files
};

/**
 * @brief Returns the complete registry of entity definitions.
 * @return Vector of all known entity type mappings.
 * @note Static registry built at startup.
 */
const std::vector<ModelEntityDefinition>& getModelEntityDefinitions();

/**
 * @brief Finds an entity definition by JSON identifier.
 * @param name String identifier (e.g., "BABA", "TEXT_WIN").
 * @return Pointer to definition, or nullptr if not found.
 * @note Performs linear search; cache result if called frequently.
 */
const ModelEntityDefinition* findModelDefinitionByName(const std::string& name);

}  // namespace model

#endif  // MODEL_ENTITY_REGISTRY_HPP
