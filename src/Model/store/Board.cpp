#include "../../../include/Model/store/Board.hpp"

#include "../../../include/Model/store/Position.hpp"

namespace model {

Board::Board(int width, int height) : width_(width), height_(height) {}

bool Board::isInBounds(const Position& pos) const {
  return isInBounds(pos.x(), pos.y());
}

bool Board::isInBounds(int x, int y) const {
  return x >= 0 && x < width_ && y >= 0 && y < height_;
}

}  // namespace model