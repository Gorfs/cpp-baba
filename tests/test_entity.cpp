#include "catch.hpp"
#include "Model/store/Entity.hpp"
#include "Model/store/Position.hpp"
#include "Utils/Constants.hpp"

// =============================================================================
// Entity Construction & Basic Operations
// =============================================================================

TEST_CASE("Entity construction", "[Entity]") {
    SECTION("Default constructor creates entity at origin") {
        model::Entity entity;
        REQUIRE(entity.getBoardPosition() == model::Position(0, 0));
        REQUIRE(entity.getType() == constants::EntityType::BABA);
    }

    SECTION("Constructor with position") {
        model::Entity entity(5, 10);
        REQUIRE(entity.getBoardPosition() == model::Position(5, 10));
        REQUIRE(entity.getType() == constants::EntityType::BABA);
    }

    SECTION("Constructor with position and type") {
        model::Entity entity(3, 7, constants::EntityType::WALL);
        REQUIRE(entity.getBoardPosition() == model::Position(3, 7));
        REQUIRE(entity.getType() == constants::EntityType::WALL);
    }

    SECTION("Can create entities of different types") {
        model::Entity baba(0, 0, constants::EntityType::BABA);
        model::Entity wall(1, 1, constants::EntityType::WALL);
        model::Entity rock(2, 2, constants::EntityType::ROCK);
        model::Entity flag(3, 3, constants::EntityType::FLAG);

        REQUIRE(baba.getType() == constants::EntityType::BABA);
        REQUIRE(wall.getType() == constants::EntityType::WALL);
        REQUIRE(rock.getType() == constants::EntityType::ROCK);
        REQUIRE(flag.getType() == constants::EntityType::FLAG);
    }
}

TEST_CASE("Entity position management", "[Entity]") {
    model::Entity entity(5, 5, constants::EntityType::BABA);

    SECTION("Can get initial position") {
        REQUIRE(entity.getBoardPosition() == model::Position(5, 5));
    }

    SECTION("Can set new position") {
        entity.setPosition(model::Position(10, 15));
        REQUIRE(entity.getBoardPosition() == model::Position(10, 15));
    }

    SECTION("Can move entity multiple times") {
        entity.setPosition(model::Position(1, 1));
        REQUIRE(entity.getBoardPosition() == model::Position(1, 1));

        entity.setPosition(model::Position(2, 2));
        REQUIRE(entity.getBoardPosition() == model::Position(2, 2));

        entity.setPosition(model::Position(0, 0));
        REQUIRE(entity.getBoardPosition() == model::Position(0, 0));
    }
}

TEST_CASE("Entity type management", "[Entity]") {
    model::Entity entity(0, 0, constants::EntityType::BABA);

    SECTION("getType and getEntityType return same value") {
        REQUIRE(entity.getType() == entity.getEntityType());
    }

    SECTION("Can change entity type") {
        entity.setEntityType(constants::EntityType::WALL);
        REQUIRE(entity.getType() == constants::EntityType::WALL);
        REQUIRE(entity.getEntityType() == constants::EntityType::WALL);
    }

    SECTION("Can change type multiple times") {
        entity.setEntityType(constants::EntityType::ROCK);
        REQUIRE(entity.getType() == constants::EntityType::ROCK);

        entity.setEntityType(constants::EntityType::FLAG);
        REQUIRE(entity.getType() == constants::EntityType::FLAG);

        entity.setEntityType(constants::EntityType::BABA);
        REQUIRE(entity.getType() == constants::EntityType::BABA);
    }
}

// =============================================================================
// Entity Properties System
// =============================================================================

TEST_CASE("Entity property addition", "[Entity]") {
    model::Entity entity(0, 0, constants::EntityType::BABA);

    SECTION("Entity starts with no properties") {
        REQUIRE(entity.getProperties().empty());
        REQUIRE_FALSE(entity.hasProperty(constants::PropertyType::YOU));
        REQUIRE_FALSE(entity.hasProperty(constants::PropertyType::PUSH));
    }

    SECTION("Can add YOU property") {
        bool added = entity.addProperty(constants::PropertyType::YOU);
        REQUIRE(added);
        REQUIRE(entity.hasProperty(constants::PropertyType::YOU));
        REQUIRE(entity.getProperties().size() == 1);
    }

    SECTION("Can add multiple properties") {
        entity.addProperty(constants::PropertyType::YOU);
        entity.addProperty(constants::PropertyType::PUSH);
        entity.addProperty(constants::PropertyType::WIN);

        REQUIRE(entity.hasProperty(constants::PropertyType::YOU));
        REQUIRE(entity.hasProperty(constants::PropertyType::PUSH));
        REQUIRE(entity.hasProperty(constants::PropertyType::WIN));
        REQUIRE(entity.getProperties().size() == 3);
    }

    SECTION("Adding duplicate property returns false") {
        entity.addProperty(constants::PropertyType::YOU);
        bool added_again = entity.addProperty(constants::PropertyType::YOU);

        REQUIRE_FALSE(added_again);
        REQUIRE(entity.getProperties().size() == 1);
    }

    SECTION("Can add all property types") {
        entity.addProperty(constants::PropertyType::YOU);
        entity.addProperty(constants::PropertyType::WIN);
        entity.addProperty(constants::PropertyType::PUSH);
        entity.addProperty(constants::PropertyType::PULL);
        entity.addProperty(constants::PropertyType::STOP);
        entity.addProperty(constants::PropertyType::HOT);
        entity.addProperty(constants::PropertyType::MELT);
        entity.addProperty(constants::PropertyType::SINK);
        entity.addProperty(constants::PropertyType::OPEN);
        entity.addProperty(constants::PropertyType::FLOAT);
        entity.addProperty(constants::PropertyType::DEFEAT);
        entity.addProperty(constants::PropertyType::LOCK);

        REQUIRE(entity.getProperties().size() == 12);
    }
}

TEST_CASE("Entity property removal", "[Entity]") {
    model::Entity entity(0, 0, constants::EntityType::BABA);

    SECTION("Removing non-existent property returns false") {
        bool removed = entity.removeProperty(constants::PropertyType::YOU);
        REQUIRE_FALSE(removed);
    }

    SECTION("Can remove existing property") {
        entity.addProperty(constants::PropertyType::YOU);
        REQUIRE(entity.hasProperty(constants::PropertyType::YOU));

        bool removed = entity.removeProperty(constants::PropertyType::YOU);
        REQUIRE(removed);
        REQUIRE_FALSE(entity.hasProperty(constants::PropertyType::YOU));
        REQUIRE(entity.getProperties().empty());
    }

    SECTION("Can remove specific property from multiple") {
        entity.addProperty(constants::PropertyType::YOU);
        entity.addProperty(constants::PropertyType::PUSH);
        entity.addProperty(constants::PropertyType::WIN);

        entity.removeProperty(constants::PropertyType::PUSH);

        REQUIRE(entity.hasProperty(constants::PropertyType::YOU));
        REQUIRE_FALSE(entity.hasProperty(constants::PropertyType::PUSH));
        REQUIRE(entity.hasProperty(constants::PropertyType::WIN));
        REQUIRE(entity.getProperties().size() == 2);
    }

    SECTION("Removing same property twice returns false second time") {
        entity.addProperty(constants::PropertyType::YOU);

        bool first_remove = entity.removeProperty(constants::PropertyType::YOU);
        bool second_remove = entity.removeProperty(constants::PropertyType::YOU);

        REQUIRE(first_remove);
        REQUIRE_FALSE(second_remove);
    }
}

TEST_CASE("Entity property reset", "[Entity]") {
    model::Entity entity(0, 0, constants::EntityType::BABA);

    SECTION("Reset on empty properties does nothing") {
        entity.resetProperties();
        REQUIRE(entity.getProperties().empty());
    }

    SECTION("Reset removes all properties") {
        entity.addProperty(constants::PropertyType::YOU);
        entity.addProperty(constants::PropertyType::PUSH);
        entity.addProperty(constants::PropertyType::WIN);

        REQUIRE(entity.getProperties().size() == 3);

        entity.resetProperties();

        REQUIRE(entity.getProperties().empty());
        REQUIRE_FALSE(entity.hasProperty(constants::PropertyType::YOU));
        REQUIRE_FALSE(entity.hasProperty(constants::PropertyType::PUSH));
        REQUIRE_FALSE(entity.hasProperty(constants::PropertyType::WIN));
    }

    SECTION("Can add properties after reset") {
        entity.addProperty(constants::PropertyType::YOU);
        entity.resetProperties();
        entity.addProperty(constants::PropertyType::STOP);

        REQUIRE(entity.hasProperty(constants::PropertyType::STOP));
        REQUIRE_FALSE(entity.hasProperty(constants::PropertyType::YOU));
        REQUIRE(entity.getProperties().size() == 1);
    }
}

TEST_CASE("Entity property queries", "[Entity]") {
    model::Entity entity(0, 0, constants::EntityType::BABA);

    SECTION("hasProperty correctly identifies absent properties") {
        REQUIRE_FALSE(entity.hasProperty(constants::PropertyType::YOU));
        REQUIRE_FALSE(entity.hasProperty(constants::PropertyType::WIN));
        REQUIRE_FALSE(entity.hasProperty(constants::PropertyType::PUSH));
    }

    SECTION("hasProperty correctly identifies present properties") {
        entity.addProperty(constants::PropertyType::YOU);
        entity.addProperty(constants::PropertyType::WIN);

        REQUIRE(entity.hasProperty(constants::PropertyType::YOU));
        REQUIRE(entity.hasProperty(constants::PropertyType::WIN));
        REQUIRE_FALSE(entity.hasProperty(constants::PropertyType::PUSH));
    }

    SECTION("getProperties returns const reference") {
        entity.addProperty(constants::PropertyType::YOU);
        entity.addProperty(constants::PropertyType::PUSH);

        const auto& props = entity.getProperties();
        REQUIRE(props.size() == 2);

        // Verify it's a real reference (modifying entity affects returned ref)
        entity.addProperty(constants::PropertyType::WIN);
        REQUIRE(props.size() == 3);
    }
}

// =============================================================================
// Entity Equality & Comparison
// =============================================================================

TEST_CASE("Entity equality", "[Entity]") {
    SECTION("Entities with same position and type are equal") {
        model::Entity entity1(5, 10, constants::EntityType::BABA);
        model::Entity entity2(5, 10, constants::EntityType::BABA);

        REQUIRE(entity1 == entity2);
        REQUIRE_FALSE(entity1 != entity2);
    }

    SECTION("Entities with different positions are not equal") {
        model::Entity entity1(5, 10, constants::EntityType::BABA);
        model::Entity entity2(6, 10, constants::EntityType::BABA);

        REQUIRE(entity1 != entity2);
        REQUIRE_FALSE(entity1 == entity2);
    }

    SECTION("Entities with different types are not equal") {
        model::Entity entity1(5, 10, constants::EntityType::BABA);
        model::Entity entity2(5, 10, constants::EntityType::WALL);

        REQUIRE(entity1 != entity2);
        REQUIRE_FALSE(entity1 == entity2);
    }

    SECTION("Properties do not affect equality") {
        model::Entity entity1(5, 10, constants::EntityType::BABA);
        model::Entity entity2(5, 10, constants::EntityType::BABA);

        entity1.addProperty(constants::PropertyType::YOU);
        entity2.addProperty(constants::PropertyType::PUSH);

        // Still equal despite different properties
        REQUIRE(entity1 == entity2);
    }

    SECTION("Entity equals itself") {
        model::Entity entity(5, 10, constants::EntityType::BABA);
        REQUIRE(entity == entity);
    }
}

// =============================================================================
// Entity Copy Semantics
// =============================================================================

TEST_CASE("Entity copy constructor", "[Entity]") {
    SECTION("Copy has same position and type") {
        model::Entity original(5, 10, constants::EntityType::WALL);
        model::Entity copy(original);

        REQUIRE(copy.getBoardPosition() == original.getBoardPosition());
        REQUIRE(copy.getType() == original.getType());
        REQUIRE(copy == original);
    }

    SECTION("Copy has same properties") {
        model::Entity original(5, 10, constants::EntityType::BABA);
        original.addProperty(constants::PropertyType::YOU);
        original.addProperty(constants::PropertyType::PUSH);

        model::Entity copy(original);

        REQUIRE(copy.hasProperty(constants::PropertyType::YOU));
        REQUIRE(copy.hasProperty(constants::PropertyType::PUSH));
        REQUIRE(copy.getProperties().size() == 2);
    }

    SECTION("Copy is independent (changing copy doesn't affect original)") {
        model::Entity original(5, 10, constants::EntityType::BABA);
        original.addProperty(constants::PropertyType::YOU);

        model::Entity copy(original);
        copy.setPosition(model::Position(20, 30));
        copy.setEntityType(constants::EntityType::WALL);
        copy.addProperty(constants::PropertyType::STOP);

        // Original unchanged
        REQUIRE(original.getBoardPosition() == model::Position(5, 10));
        REQUIRE(original.getType() == constants::EntityType::BABA);
        REQUIRE(original.hasProperty(constants::PropertyType::YOU));
        REQUIRE_FALSE(original.hasProperty(constants::PropertyType::STOP));
    }
}

TEST_CASE("Entity assignment operator", "[Entity]") {
    SECTION("Assignment copies position, type, and properties") {
        model::Entity original(5, 10, constants::EntityType::WALL);
        original.addProperty(constants::PropertyType::STOP);

        model::Entity assigned(0, 0, constants::EntityType::BABA);
        assigned = original;

        REQUIRE(assigned.getBoardPosition() == model::Position(5, 10));
        REQUIRE(assigned.getType() == constants::EntityType::WALL);
        REQUIRE(assigned.hasProperty(constants::PropertyType::STOP));
    }

    SECTION("Self-assignment is safe") {
        model::Entity entity(5, 10, constants::EntityType::BABA);
        entity.addProperty(constants::PropertyType::YOU);

        entity = entity;

        REQUIRE(entity.getBoardPosition() == model::Position(5, 10));
        REQUIRE(entity.getType() == constants::EntityType::BABA);
        REQUIRE(entity.hasProperty(constants::PropertyType::YOU));
    }

    SECTION("Assignment replaces previous properties") {
        model::Entity entity1(1, 1, constants::EntityType::BABA);
        entity1.addProperty(constants::PropertyType::YOU);
        entity1.addProperty(constants::PropertyType::PUSH);

        model::Entity entity2(2, 2, constants::EntityType::WALL);
        entity2.addProperty(constants::PropertyType::STOP);

        entity2 = entity1;

        REQUIRE(entity2.hasProperty(constants::PropertyType::YOU));
        REQUIRE(entity2.hasProperty(constants::PropertyType::PUSH));
        REQUIRE_FALSE(entity2.hasProperty(constants::PropertyType::STOP));
        REQUIRE(entity2.getProperties().size() == 2);
    }
}

// =============================================================================
// Entity Complex Scenarios
// =============================================================================

TEST_CASE("Entity with TEXT types", "[Entity]") {
    SECTION("Can create TEXT entity types") {
        model::Entity text_baba(0, 0, constants::EntityType::TEXT_BABA);
        model::Entity text_wall(1, 1, constants::EntityType::TEXT_WALL);
        model::Entity text_is(2, 2, constants::EntityType::TEXT_IS);

        REQUIRE(text_baba.getType() == constants::EntityType::TEXT_BABA);
        REQUIRE(text_wall.getType() == constants::EntityType::TEXT_WALL);
        REQUIRE(text_is.getType() == constants::EntityType::TEXT_IS);
    }

    SECTION("TEXT entities can have properties") {
        model::Entity text_you(0, 0, constants::EntityType::TEXT_YOU);
        text_you.addProperty(constants::PropertyType::PUSH);

        REQUIRE(text_you.hasProperty(constants::PropertyType::PUSH));
    }
}

TEST_CASE("Entity property combinations", "[Entity]") {
    model::Entity entity(0, 0, constants::EntityType::BABA);

    SECTION("Common combination: YOU + PUSH") {
        entity.addProperty(constants::PropertyType::YOU);
        entity.addProperty(constants::PropertyType::PUSH);

        REQUIRE(entity.hasProperty(constants::PropertyType::YOU));
        REQUIRE(entity.hasProperty(constants::PropertyType::PUSH));
    }

    SECTION("Wall combination: STOP + PUSH") {
        entity.setEntityType(constants::EntityType::WALL);
        entity.addProperty(constants::PropertyType::STOP);
        entity.addProperty(constants::PropertyType::PUSH);

        REQUIRE(entity.hasProperty(constants::PropertyType::STOP));
        REQUIRE(entity.hasProperty(constants::PropertyType::PUSH));
    }

    SECTION("Win object: WIN property") {
        entity.setEntityType(constants::EntityType::FLAG);
        entity.addProperty(constants::PropertyType::WIN);

        REQUIRE(entity.hasProperty(constants::PropertyType::WIN));
    }

    SECTION("Dangerous objects: HOT, DEFEAT, SINK") {
        entity.setEntityType(constants::EntityType::LAVA);
        entity.addProperty(constants::PropertyType::HOT);
        entity.addProperty(constants::PropertyType::DEFEAT);
        entity.addProperty(constants::PropertyType::SINK);

        REQUIRE(entity.hasProperty(constants::PropertyType::HOT));
        REQUIRE(entity.hasProperty(constants::PropertyType::DEFEAT));
        REQUIRE(entity.hasProperty(constants::PropertyType::SINK));
    }
}

TEST_CASE("Entity lifecycle simulation", "[Entity]") {
    model::Entity baba(2, 3, constants::EntityType::BABA);

    SECTION("BABA becomes YOU") {
        baba.addProperty(constants::PropertyType::YOU);
        baba.addProperty(constants::PropertyType::PUSH);

        REQUIRE(baba.hasProperty(constants::PropertyType::YOU));
        REQUIRE(baba.hasProperty(constants::PropertyType::PUSH));
    }

    SECTION("BABA moves") {
        baba.setPosition(model::Position(3, 3));
        REQUIRE(baba.getBoardPosition() == model::Position(3, 3));

        baba.setPosition(model::Position(4, 3));
        REQUIRE(baba.getBoardPosition() == model::Position(4, 3));
    }

    SECTION("Rule changes: BABA loses YOU") {
        baba.addProperty(constants::PropertyType::YOU);
        REQUIRE(baba.hasProperty(constants::PropertyType::YOU));

        baba.removeProperty(constants::PropertyType::YOU);
        REQUIRE_FALSE(baba.hasProperty(constants::PropertyType::YOU));
    }

    SECTION("BABA transforms into WALL") {
        baba.setEntityType(constants::EntityType::WALL);
        REQUIRE(baba.getType() == constants::EntityType::WALL);
    }
}
