// simple place for enums & constants
#ifndef CONFIG_CONSTANTS_HPP
#define CONFIG_CONSTANTS_HPP

#include <cstdint>
#include <string>

namespace config
{

  // types of entities in baba is you (non-exhaustive)
  enum class EntityType : std::uint8_t
  {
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

  enum class PropertyType : std::uint8_t
  {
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
  enum class GameState : std::uint8_t
  {
    Menu,
    Playing,
    Paused,
    Quit
  };

  // directions (like for movement)
  enum class Direction : std::uint8_t
  {
    Left,
    Right,
    Up,
    Down
  };

  // application name
  static const std::string APP_NAME = "Baba Is You";

  // basic numeric constants for the window and board
  static const int TILE_SIZE = 32;
  static const int BOARD_WIDTH = 25;
  static const int BOARD_HEIGHT = 18;
  static const int WINDOW_WIDTH = BOARD_WIDTH * TILE_SIZE;   // = 800
  static const int WINDOW_HEIGHT = BOARD_HEIGHT * TILE_SIZE; // = 576 (au lieu de 600)

} // namespace config

#endif // CONFIG_CONSTANTS_HPP
