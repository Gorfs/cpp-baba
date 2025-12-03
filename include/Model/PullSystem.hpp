#ifndef MODEL_PUSHSYSTEM_HPP
#define MODEL_PUSHSYSTEM_HPP

#include "Model/Entity.hpp"
#include "Model/Position.hpp"
#include "Utils/Constants.hpp"
#include "Model/EntityManager.hpp"

namespace model {

bool tryPull(EntityManager& entityManager, Entity* puller, constants::Direction dir);

}  // namespace model

#endif  // MODEL_PUSHSYSTEM_HPP
