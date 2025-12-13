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
                                      Quit };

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

static const std::vector<std::string> MENU_ITEMS = {"Play", "Options", "Quit"};

// Sprite sheet top-left coordinates (pixel) for slicing
// Use internal linkage (static) in header to avoid duplicate symbols without
//
// extern/inline characterObjects.png
static const std::pair<int, int> BABA_SPRITE_RECT_START{26, 1};
static const std::pair<int, int> WALL_SPRITE_RECT_START{476, 1501};
static const std::pair<int, int> LAVA_SPRITE_RECT_START{476, 2123};
static const std::pair<int, int> WATER_SPRITE_RECT_START{476, 1576};
// staticObjects.png (placeholder until confirmed)
static const std::pair<int, int> FLAG_SPRITE_RECT_START{101, 226};

static const std::pair<int, int> TEXT_IS_SPRITE_RECT_START{276, 76};
static const std::pair<int, int> TEXT_PUSH_SPRITE_RECT_START{76, 2894};
// static const std::pair<int, int> TEXT_PUSH_SPRITE_RECT_START{76, 2084};
static const std::pair<int, int> TEXT_STOP_SPRITE_RECT_START{251, 2894};
static const std::pair<int, int> TEXT_WALL_SPRITE_RECT_START{426, 1501};
static const std::pair<int, int> TEXT_BABA_SPRITE_RECT_START{1, 1};     // Placeholder
static const std::pair<int, int> TEXT_YOU_SPRITE_RECT_START{226, 226};  // Placeholder

}  // namespace constants

#endif  // UTILS_CONSTANTS_HPP
