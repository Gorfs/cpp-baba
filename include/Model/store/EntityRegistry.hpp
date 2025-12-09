#ifndef MODEL_ENTITY_REGISTRY_HPP
#define MODEL_ENTITY_REGISTRY_HPP

#include <string>
#include <vector>

#include "Utils/Constants.hpp"

namespace model {

struct ModelEntityDefinition {
  constants::EntityType type;
  const char* jsonId;
};

const std::vector<ModelEntityDefinition>& getModelEntityDefinitions();
const ModelEntityDefinition* findModelDefinitionByName(const std::string& name);

}  // namespace model

#endif  // MODEL_ENTITY_REGISTRY_HPP
