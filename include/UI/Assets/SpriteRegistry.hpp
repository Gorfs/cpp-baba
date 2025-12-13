#ifndef UI_SPRITE_REGISTRY_HPP
#define UI_SPRITE_REGISTRY_HPP

#include <utility>
#include <vector>

#include "Utils/Constants.hpp"

namespace ui {

enum TextureGroup {
  Characters,
  Tiled,
  Static,
  Text,
  objects
};


/**
 * @struct SpriteDefinition
 * type : Le type d'entite correspondant
 * textureGroup : Le groupe de texture ou se trouve le sprite
 * spriteTopLeft : La position du sprite dans la texture (en pixels)
 * zIndex : L'indice de profondeur du sprite
 * Utiliser pour determiner l'ordre du dessinage des sprites
 * Plus la valeur est basse, plus le sprite est dessiné tôt (donc en arrière-plan)
 */
struct SpriteDefinition {
  constants::EntityType type;
  TextureGroup textureGroup;
  std::pair<int, int> spriteTopLeft;
  int zIndex;
  bool isDirectional = false;
  bool isAnimated = false;

  SpriteDefinition(constants::EntityType t, TextureGroup g,
                   std::pair<int, int> p, int z, bool dir = false,
                   bool anim = false)
      : type(t),
        textureGroup(g),
        spriteTopLeft(p),
        zIndex(z),
        isDirectional(dir),
        isAnimated(anim) {}
};

const std::vector<SpriteDefinition>& getSpriteDefinitions();
const SpriteDefinition* findSpriteDefinition(constants::EntityType type);

}  // namespace ui

#endif  // UI_SPRITE_REGISTRY_HPP
