#include "catch.hpp"
#include "Model/GameState.hpp"
#include "Model/store/Board.hpp"
#include "Model/manager/EntityManager.hpp"
#include "Model/store/Entity.hpp"
#include "Utils/Constants.hpp"

// =============================================================================
// GameState Construction & Basic State Management
// =============================================================================

TEST_CASE("GameState construction", "[GameState]") {
    SECTION("Default constructor starts in Menu state") {
        model::GameState gameState;
        REQUIRE(gameState.getCurrentState() == constants::GameState::Menu);
        REQUIRE(gameState.isMenu());
        REQUIRE_FALSE(gameState.isPlaying());
        REQUIRE_FALSE(gameState.isPaused());
        REQUIRE_FALSE(gameState.shouldQuit());
    }
}

TEST_CASE("GameState direct state changes", "[GameState]") {
    model::GameState gameState;

    SECTION("Can set to Playing state") {
        gameState.setState(constants::GameState::Playing);
        REQUIRE(gameState.getCurrentState() == constants::GameState::Playing);
        REQUIRE(gameState.isPlaying());
        REQUIRE_FALSE(gameState.isMenu());
        REQUIRE_FALSE(gameState.isPaused());
        REQUIRE_FALSE(gameState.shouldQuit());
    }

    SECTION("Can set to Paused state") {
        gameState.setState(constants::GameState::Paused);
        REQUIRE(gameState.getCurrentState() == constants::GameState::Paused);
        REQUIRE(gameState.isPaused());
        REQUIRE_FALSE(gameState.isPlaying());
        REQUIRE_FALSE(gameState.isMenu());
        REQUIRE_FALSE(gameState.shouldQuit());
    }

    SECTION("Can set to Quit state") {
        gameState.setState(constants::GameState::Quit);
        REQUIRE(gameState.getCurrentState() == constants::GameState::Quit);
        REQUIRE(gameState.shouldQuit());
        REQUIRE_FALSE(gameState.isPlaying());
        REQUIRE_FALSE(gameState.isPaused());
        REQUIRE_FALSE(gameState.isMenu());
    }

    SECTION("Can return to Menu state") {
        gameState.setState(constants::GameState::Playing);
        gameState.setState(constants::GameState::Menu);
        REQUIRE(gameState.isMenu());
        REQUIRE(gameState.getCurrentState() == constants::GameState::Menu);
    }
}

// =============================================================================
// GameState Toggle Pause Functionality
// =============================================================================

TEST_CASE("GameState pause toggling", "[GameState]") {
    model::GameState gameState;

    SECTION("Toggle from Playing to Paused") {
        gameState.setState(constants::GameState::Playing);
        gameState.togglePause();

        REQUIRE(gameState.isPaused());
        REQUIRE_FALSE(gameState.isPlaying());
    }

    SECTION("Toggle from Paused back to Playing") {
        gameState.setState(constants::GameState::Playing);
        gameState.togglePause();  // Playing -> Paused
        gameState.togglePause();  // Paused -> Playing

        REQUIRE(gameState.isPlaying());
        REQUIRE_FALSE(gameState.isPaused());
    }

    SECTION("Multiple toggles alternate correctly") {
        gameState.setState(constants::GameState::Playing);

        gameState.togglePause();
        REQUIRE(gameState.isPaused());

        gameState.togglePause();
        REQUIRE(gameState.isPlaying());

        gameState.togglePause();
        REQUIRE(gameState.isPaused());

        gameState.togglePause();
        REQUIRE(gameState.isPlaying());
    }

    SECTION("Toggle has no effect in Menu state") {
        gameState.setState(constants::GameState::Menu);
        gameState.togglePause();

        REQUIRE(gameState.isMenu());
        REQUIRE_FALSE(gameState.isPlaying());
        REQUIRE_FALSE(gameState.isPaused());
    }

    SECTION("Toggle has no effect in Quit state") {
        gameState.setState(constants::GameState::Quit);
        gameState.togglePause();

        REQUIRE(gameState.shouldQuit());
        REQUIRE_FALSE(gameState.isPlaying());
        REQUIRE_FALSE(gameState.isPaused());
    }
}

// =============================================================================
// GameState Win Condition Tests
// =============================================================================

TEST_CASE("GameState win condition - basic scenarios", "[GameState]") {
    model::GameState gameState;
    model::Board board(10, 10);
    model::EntityManager entityManager(board);

    SECTION("No win when no entities exist") {
        REQUIRE_FALSE(gameState.checkWinCondition(entityManager));
    }

    SECTION("No win when only YOU entity exists (no WIN)") {
        model::Entity* baba = new model::Entity(5, 5, constants::EntityType::BABA);
        baba->addProperty(constants::PropertyType::YOU);
        entityManager.addEntity(baba);
        entityManager.update();

        REQUIRE_FALSE(gameState.checkWinCondition(entityManager));
    }

    SECTION("No win when only WIN entity exists (no YOU)") {
        model::Entity* flag = new model::Entity(5, 5, constants::EntityType::FLAG);
        flag->addProperty(constants::PropertyType::WIN);
        entityManager.addEntity(flag);
        entityManager.update();

        REQUIRE_FALSE(gameState.checkWinCondition(entityManager));
    }

    SECTION("No win when YOU and WIN are at different positions") {
        model::Entity* baba = new model::Entity(5, 5, constants::EntityType::BABA);
        baba->addProperty(constants::PropertyType::YOU);
        entityManager.addEntity(baba);

        model::Entity* flag = new model::Entity(7, 7, constants::EntityType::FLAG);
        flag->addProperty(constants::PropertyType::WIN);
        entityManager.addEntity(flag);

        entityManager.update();

        REQUIRE_FALSE(gameState.checkWinCondition(entityManager));
    }
}

TEST_CASE("GameState win condition - winning scenarios", "[GameState]") {
    model::GameState gameState;
    model::Board board(10, 10);
    model::EntityManager entityManager(board);

    SECTION("Win when YOU entity on same tile as WIN entity") {
        model::Entity* baba = new model::Entity(5, 5, constants::EntityType::BABA);
        baba->addProperty(constants::PropertyType::YOU);
        entityManager.addEntity(baba);

        model::Entity* flag = new model::Entity(5, 5, constants::EntityType::FLAG);
        flag->addProperty(constants::PropertyType::WIN);
        entityManager.addEntity(flag);

        REQUIRE(gameState.checkWinCondition(entityManager));
    }

    SECTION("Win with multiple YOU entities, one on WIN") {
        model::Entity* baba1 = new model::Entity(5, 5, constants::EntityType::BABA);
        baba1->addProperty(constants::PropertyType::YOU);
        entityManager.addEntity(baba1);

        model::Entity* baba2 = new model::Entity(3, 3, constants::EntityType::BABA);
        baba2->addProperty(constants::PropertyType::YOU);
        entityManager.addEntity(baba2);

        model::Entity* flag = new model::Entity(5, 5, constants::EntityType::FLAG);
        flag->addProperty(constants::PropertyType::WIN);
        entityManager.addEntity(flag);

        REQUIRE(gameState.checkWinCondition(entityManager));
    }

    SECTION("Win with multiple WIN entities, YOU on one") {
        model::Entity* baba = new model::Entity(5, 5, constants::EntityType::BABA);
        baba->addProperty(constants::PropertyType::YOU);
        entityManager.addEntity(baba);

        model::Entity* flag1 = new model::Entity(5, 5, constants::EntityType::FLAG);
        flag1->addProperty(constants::PropertyType::WIN);
        entityManager.addEntity(flag1);

        model::Entity* flag2 = new model::Entity(7, 7, constants::EntityType::FLAG);
        flag2->addProperty(constants::PropertyType::WIN);
        entityManager.addEntity(flag2);

        REQUIRE(gameState.checkWinCondition(entityManager));
    }
}

TEST_CASE("GameState win condition - edge cases", "[GameState]") {
    model::GameState gameState;
    model::Board board(10, 10);
    model::EntityManager entityManager(board);

    SECTION("No win when YOU entity has no YOU property") {
        model::Entity* baba = new model::Entity(5, 5, constants::EntityType::BABA);
        // Note: no YOU property added
        entityManager.addEntity(baba);

        model::Entity* flag = new model::Entity(5, 5, constants::EntityType::FLAG);
        flag->addProperty(constants::PropertyType::WIN);
        entityManager.addEntity(flag);

        entityManager.update();

        REQUIRE_FALSE(gameState.checkWinCondition(entityManager));
    }

    SECTION("No win when WIN entity has no WIN property") {
        model::Entity* baba = new model::Entity(5, 5, constants::EntityType::BABA);
        baba->addProperty(constants::PropertyType::YOU);
        entityManager.addEntity(baba);

        model::Entity* flag = new model::Entity(5, 5, constants::EntityType::FLAG);
        // Note: no WIN property added
        entityManager.addEntity(flag);

        entityManager.update();

        REQUIRE_FALSE(gameState.checkWinCondition(entityManager));
    }

    SECTION("Win at board boundaries") {
        model::Entity* baba = new model::Entity(0, 0, constants::EntityType::BABA);
        baba->addProperty(constants::PropertyType::YOU);
        entityManager.addEntity(baba);

        model::Entity* flag = new model::Entity(0, 0, constants::EntityType::FLAG);
        flag->addProperty(constants::PropertyType::WIN);
        entityManager.addEntity(flag);

        REQUIRE(gameState.checkWinCondition(entityManager));
    }

    SECTION("Win with multiple entities on same tile") {
        model::Entity* baba = new model::Entity(5, 5, constants::EntityType::BABA);
        baba->addProperty(constants::PropertyType::YOU);
        entityManager.addEntity(baba);

        model::Entity* flag = new model::Entity(5, 5, constants::EntityType::FLAG);
        flag->addProperty(constants::PropertyType::WIN);
        entityManager.addEntity(flag);

        model::Entity* wall = new model::Entity(5, 5, constants::EntityType::WALL);
        entityManager.addEntity(wall);

        REQUIRE(gameState.checkWinCondition(entityManager));
    }
}

// =============================================================================
// GameState State Transitions & Workflows
// =============================================================================

TEST_CASE("GameState typical game flow", "[GameState]") {
    model::GameState gameState;

    SECTION("Menu -> Play -> Pause -> Play -> Quit") {
        REQUIRE(gameState.isMenu());

        gameState.setState(constants::GameState::Playing);
        REQUIRE(gameState.isPlaying());

        gameState.togglePause();
        REQUIRE(gameState.isPaused());

        gameState.togglePause();
        REQUIRE(gameState.isPlaying());

        gameState.setState(constants::GameState::Quit);
        REQUIRE(gameState.shouldQuit());
    }

    SECTION("Can return to menu from playing") {
        gameState.setState(constants::GameState::Playing);
        gameState.setState(constants::GameState::Menu);

        REQUIRE(gameState.isMenu());
    }

    SECTION("Can quit from any state") {
        gameState.setState(constants::GameState::Playing);
        gameState.setState(constants::GameState::Quit);
        REQUIRE(gameState.shouldQuit());

        gameState.setState(constants::GameState::Paused);
        gameState.setState(constants::GameState::Quit);
        REQUIRE(gameState.shouldQuit());

        gameState.setState(constants::GameState::Menu);
        gameState.setState(constants::GameState::Quit);
        REQUIRE(gameState.shouldQuit());
    }
}

TEST_CASE("GameState with win condition during gameplay", "[GameState]") {
    model::GameState gameState;
    model::Board board(10, 10);
    model::EntityManager entityManager(board);

    SECTION("Game continues after win (state doesn't auto-change)") {
        gameState.setState(constants::GameState::Playing);

        model::Entity* baba = new model::Entity(5, 5, constants::EntityType::BABA);
        baba->addProperty(constants::PropertyType::YOU);
        entityManager.addEntity(baba);

        model::Entity* flag = new model::Entity(5, 5, constants::EntityType::FLAG);
        flag->addProperty(constants::PropertyType::WIN);
        entityManager.addEntity(flag);

        // Win condition met but state remains Playing
        REQUIRE(gameState.checkWinCondition(entityManager));
        REQUIRE(gameState.isPlaying());
    }
}

// =============================================================================
// GameState State Query Consistency
// =============================================================================

TEST_CASE("GameState state queries are mutually exclusive", "[GameState]") {
    model::GameState gameState;

    SECTION("Only one state query returns true at a time - Menu") {
        gameState.setState(constants::GameState::Menu);

        int trueCount = 0;
        if (gameState.isMenu()) trueCount++;
        if (gameState.isPlaying()) trueCount++;
        if (gameState.isPaused()) trueCount++;
        if (gameState.shouldQuit()) trueCount++;

        REQUIRE(trueCount == 1);
    }

    SECTION("Only one state query returns true at a time - Playing") {
        gameState.setState(constants::GameState::Playing);

        int trueCount = 0;
        if (gameState.isMenu()) trueCount++;
        if (gameState.isPlaying()) trueCount++;
        if (gameState.isPaused()) trueCount++;
        if (gameState.shouldQuit()) trueCount++;

        REQUIRE(trueCount == 1);
    }

    SECTION("Only one state query returns true at a time - Paused") {
        gameState.setState(constants::GameState::Paused);

        int trueCount = 0;
        if (gameState.isMenu()) trueCount++;
        if (gameState.isPlaying()) trueCount++;
        if (gameState.isPaused()) trueCount++;
        if (gameState.shouldQuit()) trueCount++;

        REQUIRE(trueCount == 1);
    }

    SECTION("Only one state query returns true at a time - Quit") {
        gameState.setState(constants::GameState::Quit);

        int trueCount = 0;
        if (gameState.isMenu()) trueCount++;
        if (gameState.isPlaying()) trueCount++;
        if (gameState.isPaused()) trueCount++;
        if (gameState.shouldQuit()) trueCount++;

        REQUIRE(trueCount == 1);
    }
}
