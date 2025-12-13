#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "Model/store/Board.hpp"
#include "Model/store/Position.hpp"

// =============================================================================
// Board Tests - Comprehensive Test Suite
// =============================================================================

TEST_CASE("Board construction", "[Board]") {
    SECTION("Creates board with correct dimensions") {
        model::Board board(10, 8);
        REQUIRE(board.getWidth() == 10);
        REQUIRE(board.getHeight() == 8);
    }

    SECTION("Creates small board") {
        model::Board board(1, 1);
        REQUIRE(board.getWidth() == 1);
        REQUIRE(board.getHeight() == 1);
    }

    SECTION("Creates large board") {
        model::Board board(100, 100);
        REQUIRE(board.getWidth() == 100);
        REQUIRE(board.getHeight() == 100);
    }

    SECTION("Initial win status is false") {
        model::Board board(5, 5);
        REQUIRE_FALSE(board.getWinStatus());
    }
}

TEST_CASE("Board bounds checking with Position objects", "[Board]") {
    model::Board board(5, 5);

    SECTION("Top-left corner is in bounds") {
        REQUIRE(board.isInBounds(model::Position(0, 0)));
    }

    SECTION("Bottom-right corner is in bounds") {
        REQUIRE(board.isInBounds(model::Position(4, 4)));
    }

    SECTION("Center position is in bounds") {
        REQUIRE(board.isInBounds(model::Position(2, 2)));
    }

    SECTION("Negative x is out of bounds") {
        REQUIRE_FALSE(board.isInBounds(model::Position(-1, 2)));
    }

    SECTION("Negative y is out of bounds") {
        REQUIRE_FALSE(board.isInBounds(model::Position(2, -1)));
    }

    SECTION("X at width boundary is out of bounds") {
        REQUIRE_FALSE(board.isInBounds(model::Position(5, 2)));
    }

    SECTION("Y at height boundary is out of bounds") {
        REQUIRE_FALSE(board.isInBounds(model::Position(2, 5)));
    }

    SECTION("Both coordinates out of bounds") {
        REQUIRE_FALSE(board.isInBounds(model::Position(10, 10)));
    }

    SECTION("Negative both coordinates") {
        REQUIRE_FALSE(board.isInBounds(model::Position(-5, -5)));
    }
}

TEST_CASE("Board bounds checking with direct coordinates", "[Board]") {
    model::Board board(8, 6);

    SECTION("Valid coordinates are in bounds") {
        REQUIRE(board.isInBounds(0, 0));
        REQUIRE(board.isInBounds(7, 5));
        REQUIRE(board.isInBounds(3, 3));
    }

    SECTION("Invalid coordinates are out of bounds") {
        REQUIRE_FALSE(board.isInBounds(-1, 0));
        REQUIRE_FALSE(board.isInBounds(0, -1));
        REQUIRE_FALSE(board.isInBounds(8, 5));
        REQUIRE_FALSE(board.isInBounds(7, 6));
        REQUIRE_FALSE(board.isInBounds(10, 10));
    }
}

TEST_CASE("Board edge cases", "[Board]") {
    SECTION("1x1 board boundary") {
        model::Board board(1, 1);
        REQUIRE(board.isInBounds(0, 0));
        REQUIRE_FALSE(board.isInBounds(1, 0));
        REQUIRE_FALSE(board.isInBounds(0, 1));
        REQUIRE_FALSE(board.isInBounds(1, 1));
    }

    SECTION("Rectangular board (wider than tall)") {
        model::Board board(10, 5);
        REQUIRE(board.isInBounds(9, 4));
        REQUIRE_FALSE(board.isInBounds(10, 4));
        REQUIRE_FALSE(board.isInBounds(9, 5));
    }

    SECTION("Rectangular board (taller than wide)") {
        model::Board board(3, 10);
        REQUIRE(board.isInBounds(2, 9));
        REQUIRE_FALSE(board.isInBounds(3, 9));
        REQUIRE_FALSE(board.isInBounds(2, 10));
    }
}

TEST_CASE("Board dimension updates", "[Board]") {
    model::Board board(5, 5);

    SECTION("Can update dimensions") {
        board.setDimensions(10, 8);
        REQUIRE(board.getWidth() == 10);
        REQUIRE(board.getHeight() == 8);
    }

    SECTION("Bounds checking reflects new dimensions") {
        board.setDimensions(3, 3);
        REQUIRE(board.isInBounds(2, 2));
        REQUIRE_FALSE(board.isInBounds(3, 2));
        REQUIRE_FALSE(board.isInBounds(2, 3));
    }

    SECTION("Can increase dimensions") {
        board.setDimensions(20, 15);
        REQUIRE(board.isInBounds(19, 14));
        REQUIRE_FALSE(board.isInBounds(20, 14));
    }

    SECTION("Can decrease dimensions") {
        board.setDimensions(2, 2);
        REQUIRE(board.isInBounds(1, 1));
        REQUIRE_FALSE(board.isInBounds(4, 4));  // Previously valid
    }
}

TEST_CASE("Board win status", "[Board]") {
    model::Board board(5, 5);

    SECTION("Win status defaults to false") {
        REQUIRE_FALSE(board.getWinStatus());
    }

    SECTION("Can set win status to true") {
        board.setWinStatus(true);
        REQUIRE(board.getWinStatus());
    }

    SECTION("Can toggle win status") {
        board.setWinStatus(true);
        REQUIRE(board.getWinStatus());
        board.setWinStatus(false);
        REQUIRE_FALSE(board.getWinStatus());
    }

    SECTION("Win status persists across dimension changes") {
        board.setWinStatus(true);
        board.setDimensions(10, 10);
        REQUIRE(board.getWinStatus());
    }
}

TEST_CASE("Board copy semantics", "[Board]") {
    SECTION("Copy constructor creates independent copy") {
        model::Board board1(5, 5);
        board1.setWinStatus(true);

        model::Board board2(board1);
        REQUIRE(board2.getWidth() == 5);
        REQUIRE(board2.getHeight() == 5);
        REQUIRE(board2.getWinStatus() == true);

        // Verify independence
        board2.setDimensions(10, 10);
        board2.setWinStatus(false);
        REQUIRE(board1.getWidth() == 5);
        REQUIRE(board1.getWinStatus() == true);
    }

    SECTION("Assignment operator works correctly") {
        model::Board board1(8, 6);
        board1.setWinStatus(true);

        model::Board board2(3, 3);
        board2 = board1;

        REQUIRE(board2.getWidth() == 8);
        REQUIRE(board2.getHeight() == 6);
        REQUIRE(board2.getWinStatus() == true);
    }
}

// =============================================================================
// Position Tests - Comprehensive Test Suite
// =============================================================================

TEST_CASE("Position construction", "[Position]") {
    SECTION("Default constructor creates position at origin") {
        model::Position pos;
        REQUIRE(pos.x() == 0);
        REQUIRE(pos.y() == 0);
    }

    SECTION("Constructor with parameters") {
        model::Position pos(5, 10);
        REQUIRE(pos.x() == 5);
        REQUIRE(pos.y() == 10);
    }

    SECTION("Negative coordinates are valid") {
        model::Position pos(-3, -7);
        REQUIRE(pos.x() == -3);
        REQUIRE(pos.y() == -7);
    }
}

TEST_CASE("Position setters", "[Position]") {
    model::Position pos(0, 0);

    SECTION("Can set x coordinate") {
        pos.setX(15);
        REQUIRE(pos.x() == 15);
        REQUIRE(pos.y() == 0);  // y unchanged
    }

    SECTION("Can set y coordinate") {
        pos.setY(20);
        REQUIRE(pos.x() == 0);  // x unchanged
        REQUIRE(pos.y() == 20);
    }

    SECTION("Can set both coordinates") {
        pos.set(7, 13);
        REQUIRE(pos.x() == 7);
        REQUIRE(pos.y() == 13);
    }

    SECTION("Can set negative coordinates") {
        pos.set(-5, -10);
        REQUIRE(pos.x() == -5);
        REQUIRE(pos.y() == -10);
    }
}

TEST_CASE("Position equality", "[Position]") {
    SECTION("Identical positions are equal") {
        model::Position pos1(5, 10);
        model::Position pos2(5, 10);
        REQUIRE(pos1 == pos2);
    }

    SECTION("Different x makes positions unequal") {
        model::Position pos1(5, 10);
        model::Position pos2(6, 10);
        REQUIRE(pos1 != pos2);
    }

    SECTION("Different y makes positions unequal") {
        model::Position pos1(5, 10);
        model::Position pos2(5, 11);
        REQUIRE(pos1 != pos2);
    }

    SECTION("Both coordinates different makes positions unequal") {
        model::Position pos1(5, 10);
        model::Position pos2(7, 13);
        REQUIRE(pos1 != pos2);
    }

    SECTION("Position equals itself") {
        model::Position pos(5, 10);
        REQUIRE(pos == pos);
    }
}

TEST_CASE("Position assignment", "[Position]") {
    SECTION("Assignment copies values") {
        model::Position pos1(5, 10);
        model::Position pos2(0, 0);

        pos2 = pos1;
        REQUIRE(pos2.x() == 5);
        REQUIRE(pos2.y() == 10);
    }

    SECTION("Self-assignment is safe") {
        model::Position pos(5, 10);
        pos = pos;
        REQUIRE(pos.x() == 5);
        REQUIRE(pos.y() == 10);
    }

    SECTION("Chained assignment works") {
        model::Position pos1(5, 10);
        model::Position pos2(0, 0);
        model::Position pos3(0, 0);

        pos3 = pos2 = pos1;
        REQUIRE(pos2 == pos1);
        REQUIRE(pos3 == pos1);
    }
}

TEST_CASE("Position mutation", "[Position]") {
    SECTION("Can move position right") {
        model::Position pos(5, 10);
        pos.setX(pos.x() + 1);
        REQUIRE(pos == model::Position(6, 10));
    }

    SECTION("Can move position left") {
        model::Position pos(5, 10);
        pos.setX(pos.x() - 1);
        REQUIRE(pos == model::Position(4, 10));
    }

    SECTION("Can move position down") {
        model::Position pos(5, 10);
        pos.setY(pos.y() + 1);
        REQUIRE(pos == model::Position(5, 11));
    }

    SECTION("Can move position up") {
        model::Position pos(5, 10);
        pos.setY(pos.y() - 1);
        REQUIRE(pos == model::Position(5, 9));
    }

    SECTION("Can move diagonally") {
        model::Position pos(5, 10);
        pos.set(pos.x() + 2, pos.y() - 3);
        REQUIRE(pos == model::Position(7, 7));
    }
}

// =============================================================================
// Integration Tests - Board + Position
// =============================================================================

TEST_CASE("Board and Position integration", "[Board][Position]") {
    model::Board board(10, 10);

    SECTION("Valid movement stays in bounds") {
        model::Position pos(5, 5);
        REQUIRE(board.isInBounds(pos));

        pos.setX(pos.x() + 1);
        REQUIRE(board.isInBounds(pos));

        pos.setY(pos.y() + 1);
        REQUIRE(board.isInBounds(pos));
    }

    SECTION("Movement can go out of bounds") {
        model::Position pos(9, 9);
        REQUIRE(board.isInBounds(pos));

        pos.setX(pos.x() + 1);
        REQUIRE_FALSE(board.isInBounds(pos));
    }

    SECTION("Can check all positions on board") {
        int inBoundsCount = 0;
        for (int y = -1; y <= 10; ++y) {
            for (int x = -1; x <= 10; ++x) {
                if (board.isInBounds(model::Position(x, y))) {
                    inBoundsCount++;
                }
            }
        }
        REQUIRE(inBoundsCount == 100);  // 10x10 board
    }
}
