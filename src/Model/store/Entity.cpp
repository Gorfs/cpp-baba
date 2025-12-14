#include "Model/store/Entity.hpp"

#include "Utils/Helpers.hpp"

namespace model {

void Entity::update() {
  // no per-frame model logic by default
}
bool Entity::addProperty(constants::PropertyType p) {
  if(this->hasProperty(p)) return false;
  properties_.push_back(p);
  return true;
}

void Entity::setEntityType(constants::EntityType newType){
  type_ = newType ;
}

constants::Direction Entity::getFacingDirection() const{ return _facing_direction; }

void Entity::setFacingDirection(constants::Direction dir){ _facing_direction = dir; }

bool Entity::removeProperty(constants::PropertyType p) {
  for(size_t i = 0; i < properties_.size(); i++) {
    if (properties_[i] == p) {
      properties_.erase(properties_.begin() + i);
      return true;
    }
  }
  return false;
}

void Entity::resetProperties() {
  properties_.clear();
}

constants::EntityType Entity::getRepresentedEntityType() const {
  switch (type_) {
    case constants::EntityType::TEXT_BABA: return constants::EntityType::BABA;
    case constants::EntityType::TEXT_WALL: return constants::EntityType::WALL;
    case constants::EntityType::TEXT_ROCK: return constants::EntityType::ROCK;
    case constants::EntityType::TEXT_FLAG: return constants::EntityType::FLAG;
    case constants::EntityType::TEXT_LAVA: return constants::EntityType::LAVA;
    case constants::EntityType::TEXT_SKULL: return constants::EntityType::SKULL;
    case constants::EntityType::TEXT_WATER: return constants::EntityType::WATER;
    case constants::EntityType::TEXT_KEY : return constants::EntityType::KEY;

    default: return constants::EntityType::ENTITY_NONE;
  }
}

constants::PropertyType Entity::getRepresentedPropertyType() const {
  switch (type_) {
    case constants::EntityType::TEXT_YOU: return constants::PropertyType::YOU;
    case constants::EntityType::TEXT_WIN: return constants::PropertyType::WIN;
    case constants::EntityType::TEXT_PUSH: return constants::PropertyType::PUSH;
    case constants::EntityType::TEXT_PULL: return constants::PropertyType::PULL;
    case constants::EntityType::TEXT_STOP: return constants::PropertyType::STOP;
    case constants::EntityType::TEXT_OPEN : return constants::PropertyType::OPEN;
    case constants::EntityType::TEXT_HOT: return constants::PropertyType::HOT;
    case constants::EntityType::TEXT_MELT: return constants::PropertyType::MELT;
    case constants::EntityType::TEXT_SINK: return constants::PropertyType::SINK;
    case constants::EntityType::TEXT_FLOAT: return constants::PropertyType::FLOAT;
    case constants::EntityType::TEXT_DEFEAT: return constants::PropertyType::DEFEAT;

    case constants::EntityType::TEXT_LOCK: return constants::PropertyType::LOCK;
    default: return constants::PropertyType::PROPERTY_NONE;
  }
}

// Property-based logic replacements are inline in header; nothing here.

}  // namespace model
