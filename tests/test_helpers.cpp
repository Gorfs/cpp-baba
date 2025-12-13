#include "catch.hpp"
#include "Utils/Helpers.hpp"
#include "Model/store/Position.hpp"
#include "Utils/Constants.hpp"

// =============================================================================
// Helpers - calculateNextPosition Tests
// =============================================================================

TEST_CASE("calculateNextPosition - basic movements", "[Helpers]") {
    SECTION("Move left decreases X coordinate") {
        model::Position start(5, 5);
        model::Position next = utils::calculateNextPosition(start, constants::Direction::Left);

        REQUIRE(next.x() == 4);
        REQUIRE(next.y() == 5);
        REQUIRE(next == model::Position(4, 5));
    }

    SECTION("Move right increases X coordinate") {
        model::Position start(5, 5);
        model::Position next = utils::calculateNextPosition(start, constants::Direction::Right);

        REQUIRE(next.x() == 6);
        REQUIRE(next.y() == 5);
        REQUIRE(next == model::Position(6, 5));
    }

    SECTION("Move up decreases Y coordinate") {
        model::Position start(5, 5);
        model::Position next = utils::calculateNextPosition(start, constants::Direction::Up);

        REQUIRE(next.x() == 5);
        REQUIRE(next.y() == 4);
        REQUIRE(next == model::Position(5, 4));
    }

    SECTION("Move down increases Y coordinate") {
        model::Position start(5, 5);
        model::Position next = utils::calculateNextPosition(start, constants::Direction::Down);

        REQUIRE(next.x() == 5);
        REQUIRE(next.y() == 6);
        REQUIRE(next == model::Position(5, 6));
    }
}

TEST_CASE("calculateNextPosition - from origin", "[Helpers]") {
    model::Position origin(0, 0);

    SECTION("Move right from origin") {
        model::Position next = utils::calculateNextPosition(origin, constants::Direction::Right);
        REQUIRE(next == model::Position(1, 0));
    }

    SECTION("Move down from origin") {
        model::Position next = utils::calculateNextPosition(origin, constants::Direction::Down);
        REQUIRE(next == model::Position(0, 1));
    }

    SECTION("Move left from origin (goes negative)") {
        model::Position next = utils::calculateNextPosition(origin, constants::Direction::Left);
        REQUIRE(next == model::Position(-1, 0));
    }

    SECTION("Move up from origin (goes negative)") {
        model::Position next = utils::calculateNextPosition(origin, constants::Direction::Up);
        REQUIRE(next == model::Position(0, -1));
    }
}

TEST_CASE("calculateNextPosition - boundary cases", "[Helpers]") {
    SECTION("Move from maximum positive coordinates") {
        model::Position high(1000, 1000);

        model::Position right = utils::calculateNextPosition(high, constants::Direction::Right);
        REQUIRE(right == model::Position(1001, 1000));

        model::Position down = utils::calculateNextPosition(high, constants::Direction::Down);
        REQUIRE(down == model::Position(1000, 1001));
    }

    SECTION("Move from negative coordinates") {
        model::Position negative(-5, -10);

        model::Position left = utils::calculateNextPosition(negative, constants::Direction::Left);
        REQUIRE(left == model::Position(-6, -10));

        model::Position up = utils::calculateNextPosition(negative, constants::Direction::Up);
        REQUIRE(up == model::Position(-5, -11));

        model::Position right = utils::calculateNextPosition(negative, constants::Direction::Right);
        REQUIRE(right == model::Position(-4, -10));

        model::Position down = utils::calculateNextPosition(negative, constants::Direction::Down);
        REQUIRE(down == model::Position(-5, -9));
    }
}

TEST_CASE("calculateNextPosition - multiple moves", "[Helpers]") {
    SECTION("Chain moves in same direction") {
        model::Position pos(5, 5);

        pos = utils::calculateNextPosition(pos, constants::Direction::Right);
        REQUIRE(pos == model::Position(6, 5));

        pos = utils::calculateNextPosition(pos, constants::Direction::Right);
        REQUIRE(pos == model::Position(7, 5));

        pos = utils::calculateNextPosition(pos, constants::Direction::Right);
        REQUIRE(pos == model::Position(8, 5));
    }

    SECTION("Chain moves in different directions") {
        model::Position pos(5, 5);

        pos = utils::calculateNextPosition(pos, constants::Direction::Right);
        REQUIRE(pos == model::Position(6, 5));

        pos = utils::calculateNextPosition(pos, constants::Direction::Down);
        REQUIRE(pos == model::Position(6, 6));

        pos = utils::calculateNextPosition(pos, constants::Direction::Left);
        REQUIRE(pos == model::Position(5, 6));

        pos = utils::calculateNextPosition(pos, constants::Direction::Up);
        REQUIRE(pos == model::Position(5, 5));
    }

    SECTION("Move in square pattern returns to start") {
        model::Position start(10, 10);
        model::Position pos = start;

        pos = utils::calculateNextPosition(pos, constants::Direction::Right);
        pos = utils::calculateNextPosition(pos, constants::Direction::Down);
        pos = utils::calculateNextPosition(pos, constants::Direction::Left);
        pos = utils::calculateNextPosition(pos, constants::Direction::Up);

        REQUIRE(pos == start);
    }
}

TEST_CASE("calculateNextPosition - opposite directions cancel", "[Helpers]") {
    model::Position start(10, 10);

    SECTION("Right then Left returns to original") {
        model::Position pos = start;
        pos = utils::calculateNextPosition(pos, constants::Direction::Right);
        pos = utils::calculateNextPosition(pos, constants::Direction::Left);
        REQUIRE(pos == start);
    }

    SECTION("Left then Right returns to original") {
        model::Position pos = start;
        pos = utils::calculateNextPosition(pos, constants::Direction::Left);
        pos = utils::calculateNextPosition(pos, constants::Direction::Right);
        REQUIRE(pos == start);
    }

    SECTION("Up then Down returns to original") {
        model::Position pos = start;
        pos = utils::calculateNextPosition(pos, constants::Direction::Up);
        pos = utils::calculateNextPosition(pos, constants::Direction::Down);
        REQUIRE(pos == start);
    }

    SECTION("Down then Up returns to original") {
        model::Position pos = start;
        pos = utils::calculateNextPosition(pos, constants::Direction::Down);
        pos = utils::calculateNextPosition(pos, constants::Direction::Up);
        REQUIRE(pos == start);
    }
}

TEST_CASE("calculateNextPosition - movement patterns", "[Helpers]") {
    SECTION("Horizontal line movement") {
        model::Position pos(0, 5);

        for (int i = 0; i < 10; ++i) {
            pos = utils::calculateNextPosition(pos, constants::Direction::Right);
        }

        REQUIRE(pos == model::Position(10, 5));
    }

    SECTION("Vertical line movement") {
        model::Position pos(5, 0);

        for (int i = 0; i < 10; ++i) {
            pos = utils::calculateNextPosition(pos, constants::Direction::Down);
        }

        REQUIRE(pos == model::Position(5, 10));
    }

    SECTION("Diagonal movement (zigzag)") {
        model::Position pos(0, 0);

        pos = utils::calculateNextPosition(pos, constants::Direction::Right);
        pos = utils::calculateNextPosition(pos, constants::Direction::Down);
        pos = utils::calculateNextPosition(pos, constants::Direction::Right);
        pos = utils::calculateNextPosition(pos, constants::Direction::Down);
        pos = utils::calculateNextPosition(pos, constants::Direction::Right);
        pos = utils::calculateNextPosition(pos, constants::Direction::Down);

        REQUIRE(pos == model::Position(3, 3));
    }

    SECTION("Spiral pattern") {
        model::Position pos(5, 5);

        // Right 2
        pos = utils::calculateNextPosition(pos, constants::Direction::Right);
        pos = utils::calculateNextPosition(pos, constants::Direction::Right);

        // Down 2
        pos = utils::calculateNextPosition(pos, constants::Direction::Down);
        pos = utils::calculateNextPosition(pos, constants::Direction::Down);

        // Left 2
        pos = utils::calculateNextPosition(pos, constants::Direction::Left);
        pos = utils::calculateNextPosition(pos, constants::Direction::Left);

        // Up 1 (not closing spiral)
        pos = utils::calculateNextPosition(pos, constants::Direction::Up);

        REQUIRE(pos == model::Position(5, 6));
    }
}

TEST_CASE("calculateNextPosition - coordinate system validation", "[Helpers]") {
    SECTION("Verify top-down coordinate system (Y increases downward)") {
        model::Position pos(0, 0);

        // Moving down should increase Y
        model::Position down1 = utils::calculateNextPosition(pos, constants::Direction::Down);
        REQUIRE(down1.y() > pos.y());
        REQUIRE(down1.y() == 1);

        // Moving up should decrease Y
        model::Position up1 = utils::calculateNextPosition(pos, constants::Direction::Up);
        REQUIRE(up1.y() < pos.y());
        REQUIRE(up1.y() == -1);
    }

    SECTION("Verify horizontal coordinate system (X increases rightward)") {
        model::Position pos(0, 0);

        // Moving right should increase X
        model::Position right1 = utils::calculateNextPosition(pos, constants::Direction::Right);
        REQUIRE(right1.x() > pos.x());
        REQUIRE(right1.x() == 1);

        // Moving left should decrease X
        model::Position left1 = utils::calculateNextPosition(pos, constants::Direction::Left);
        REQUIRE(left1.x() < pos.x());
        REQUIRE(left1.x() == -1);
    }
}

TEST_CASE("calculateNextPosition - does not modify original", "[Helpers]") {
    SECTION("Original position unchanged after calculation") {
        model::Position original(10, 20);
        model::Position copy = original;

        model::Position next = utils::calculateNextPosition(original, constants::Direction::Right);

        // Original unchanged
        REQUIRE(original == copy);
        REQUIRE(original.x() == 10);
        REQUIRE(original.y() == 20);

        // Next is different
        REQUIRE(next != original);
        REQUIRE(next.x() == 11);
        REQUIRE(next.y() == 20);
    }
}

TEST_CASE("calculateNextPosition - all four directions from same point", "[Helpers]") {
    model::Position center(10, 10);

    model::Position left = utils::calculateNextPosition(center, constants::Direction::Left);
    model::Position right = utils::calculateNextPosition(center, constants::Direction::Right);
    model::Position up = utils::calculateNextPosition(center, constants::Direction::Up);
    model::Position down = utils::calculateNextPosition(center, constants::Direction::Down);

    SECTION("All four results are different") {
        REQUIRE(left != right);
        REQUIRE(left != up);
        REQUIRE(left != down);
        REQUIRE(right != up);
        REQUIRE(right != down);
        REQUIRE(up != down);
    }

    SECTION("All four results differ by exactly 1 coordinate") {
        REQUIRE(left == model::Position(9, 10));
        REQUIRE(right == model::Position(11, 10));
        REQUIRE(up == model::Position(10, 9));
        REQUIRE(down == model::Position(10, 11));
    }

    SECTION("None equal the center") {
        REQUIRE(left != center);
        REQUIRE(right != center);
        REQUIRE(up != center);
        REQUIRE(down != center);
    }
}
