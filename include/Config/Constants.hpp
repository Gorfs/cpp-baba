// simple place for enums & constants
#ifndef CONFIG_CONSTANTS_HPP
#define CONFIG_CONSTANTS_HPP

#include <cstdint>
#include <string>
#include <utility>


  // Sprite sheet top-left coordinates (pixel) for slicing
  // characterObjects.png
namespace config {


// types of entities in baba is you (non-exhaustive)
enum class EntityType : std::uint8_t {
  BABA,

  WALL,
  ROCK,
  FLAG,
  LAVA,
  SKULL,
  WATER,
  BUSH,
  KEY,
  DOOR_LOCKED,
  // les blocks qui determines les regles
  BABA_RULE,
  WALL_RULE,
  LAVA_RULE,
  ROCK_RULE,
  FLAG_RULE,
  WATER_RULE,
  SKULL_RULE,
  // les blocks avec les proprietes
  YOU_PROPERTY,
  WIN_PROPERTY,
  PUSH_PROPERTY,
  STOP_PROPERTY,
  HOT_PROPERTY,
  MELT_PROPERTY,
  SINK_PROPERTY,
  OPEN_PROPERTY,
  FLOAT_PROPERTY
};

enum class PropertyType : std::uint8_t {
  YOU,
  WIN,
  PUSH,
  STOP,
  HOT,
  MELT,
  SINK,
  OPEN,
  FLOAT
};

// game states
enum class GameState : std::uint8_t { Menu, Playing, Paused, Quit };

// directions (like for movement)
enum class Direction : std::uint8_t { Left, Right, Up, Down };

// application name
static const std::string APP_NAME = "Is You Baba?";

// basic numeric constants for the window and board
static const float SCALE = 2.f;
static const int TILE_SIZE = 24;  // la taille des tiles dans le assets.png
static const int BOARD_WIDTH = 40;
static const int BOARD_HEIGHT = 25;
static const int WINDOW_WIDTH = BOARD_WIDTH * TILE_SIZE * SCALE;
static const int WINDOW_HEIGHT = BOARD_HEIGHT * TILE_SIZE * SCALE;

// Sprite sheet top-left coordinates (pixel) for slicing
// Use internal linkage (static) in header to avoid duplicate symbols without extern/inline
// characterObjects.png
static const std::pair<int, int> BABA_SPRITE_RECT_START{26, 1};
// tiledObjects.png
static const std::pair<int, int> WALL_SPRITE_RECT_START{476, 2273};
static const std::pair<int, int> LAVA_SPRITE_RECT_START{476, 2123};
static const std::pair<int, int> WATER_SPRITE_RECT_START{476, 1576};

// staticObjects.png (placeholder until confirmed)
static const std::pair<int, int> FLAG_SPRITE_RECT_START{101, 226};

}  // namespace config

#endif  // CONFIG_CONSTANTS_HPP
