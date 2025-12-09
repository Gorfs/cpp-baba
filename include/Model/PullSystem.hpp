#ifndef MODEL_PUSHSYSTEM_HPP
#define MODEL_PUSHSYSTEM_HPP

#include "store/Entity.hpp"
#include "store/Position.hpp"
#include "Utils/Constants.hpp"
#include "manager/EntityManager.hpp"

namespace model {

bool tryPull(EntityManager& entityManager, Entity* puller, constants::Direction dir);

}  // namespace model

#endif  // MODEL_PUSHSYSTEM_HPP
