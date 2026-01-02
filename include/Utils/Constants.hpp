#ifndef UTILS_CONSTANTS_HPP
#define UTILS_CONSTANTS_HPP

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace constants {

enum EntityType : std::uint8_t {
  BABA,
  WALL,
  ROCK,
  FLAG,
  LAVA,
  SKULL,
  WATER,
  BUSH,
  KEY,
  GATE,
  // les blocks qui determines les regles
  TEXT_BABA,
  TEXT_WALL,
  TEXT_LAVA,
  TEXT_ROCK,
  TEXT_FLAG,
  TEXT_WATER,
  TEXT_SKULL,
  TEXT_GRASS,
  TEXT_LOCK,
  TEXT_KEY,
  // le block pour assigner les proprietes
  TEXT_IS,
  // les blocks avec les proprietes
  TEXT_YOU,
  TEXT_WIN,
  TEXT_PUSH,
  TEXT_PULL,
  TEXT_STOP,
  TEXT_HOT,
  TEXT_MELT,
  TEXT_SINK,
  TEXT_OPEN,
  TEXT_FLOAT,
  TEXT_DEFEAT,
  ENTITY_NONE
};

enum PropertyType : std::uint8_t {
  YOU,
  WIN,
  PUSH,
  STOP,
  HOT,
  MELT,
  SINK,
  OPEN,
  FLOAT,
  DEFEAT,
  LOCK,
  PULL,
  PROPERTY_NONE
};

enum class GameState : std::uint8_t { Menu,
                                      Playing,
                                      Paused,
                                      Victory,
                                      Quit,
                                      Settings };

enum class Direction : std::uint8_t { Left,
                                      Right,
                                      Up,
                                      Down };

static const std::string APP_NAME = "Is You Baba?";

static const float SCALE = 2.f;
static const int TILE_SIZE = 24;  // la taille des tiles dans le assets.png
static const int WINDOW_WIDTH = 1000;
static const int WINDOW_HEIGHT = 800;
static const int TITLE_FONT_SIZE = 64;

static const int NUMBER_OF_ANIMATIONS_PER_CYCLE = 3;

static const std::vector<std::string> MENU_ITEMS = {"Play", "Options", "Quit"};

// Sprite sheet top-left coordinates (pixel) for slicing
// Use internal linkage (static) in header to avoid duplicate symbols without
//


}  // namespace constants

#endif  // UTILS_CONSTANTS_HPP
