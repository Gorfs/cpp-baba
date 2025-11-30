# Baba Is You - Architecture Documentation

## Project Overview

This is a C++11 recreation of the puzzle game "Baba Is You" using SFML for graphics rendering.

## Architecture Diagram

The project follows an MVC (Model-View-Controller) architecture pattern:

```mermaid
%%{init: {'theme': 'base', 'themeVariables': { 'primaryColor': '#e1f5fe', 'primaryTextColor': '#01579b', 'primaryBorderColor': '#0288d1', 'lineColor': '#0288d1', 'secondaryColor': '#fff3e0', 'tertiaryColor': '#e8f5e9'}}}%%

classDiagram
    direction TB

    %% ============================================
    %% PACKAGE: Model
    %% ============================================
    namespace Model {
        class Board {
            -int width_
            -int height_
            -EntityManager entityManager_
            +bool hasWonLevel
            +Board(int width, int height)
            +isInBounds(Position pos) bool
            +moveEntity(Entity* entity, Direction dir) bool
            +moveEntities(vector~Entity*~ group, Direction dir)
            +getEntityManager() EntityManager&
            +getWidth() int
            +getHeight() int
            +update()
        }

        class Entity {
            -Position _board_position
            -EntityType type
            -vector~PropertyType~ properties_
            +Entity(int x, int y, EntityType type)
            +update()
            +getType() EntityType
            +getBoardPosition() Position
            +setPosition(Position pos)
            +addProperty(PropertyType p) bool
            +removeProperty(PropertyType p) bool
            +getProperties() vector~PropertyType~
            +resetProperties()
            +hasProperty(PropertyType p) bool
            +isPlayerControlled() bool
            +blocksMovement() bool
            +isPushable() bool
        }

        class EntityManager {
            -vector~Entity*~ entities_
            -vector~Entity*~ players_
            -vector~Entity*~ entitiesToDestroy_
            +addEntity(Entity* entity)
            +removeEntity(Entity* entity)
            +clear()
            +update()
            +updateEntityProperties()
            +getEntitiesAt(Position pos) vector~Entity*~
            +getAllEntities() vector~Entity*~
            +getPlayers() vector~Entity*~
            -resolveInteractions()
            -scanAndApplyRules()
            -processIsBlock(Entity* isBlock)
        }

        class Position {
            -int x_
            -int y_
            +Position(int x, int y)
            +x() int
            +y() int
            +setX(int x)
            +setY(int y)
        }

        class GameState {
            -GameState current_state_
            +getCurrentState() GameState
            +setState(GameState state)
            +isPlaying() bool
            +isPaused() bool
            +shouldQuit() bool
            +togglePause()
        }

        class PushSystem {
            +tryPush(Board& board, Entity* pusher, Direction dir)$ bool
            -canChainPush(Board& board, Position firstPos, Direction dir)$ bool
        }
    }

    %% ============================================
    %% PACKAGE: View (UI)
    %% ============================================
    namespace View {
        class Application {
            -RenderWindow window_
            -Board board_
            -GameState game_state_
            -GameController controller_
            -AssetLoader assets_
            -GameView gameView_
            -vector~string~ levelFiles_
            -size_t currentLevelIndex_
            +Application()
            +run() int
            -drawPauseOverlay()
            -selectControlledEntity()
            -loadLevelAtIndex(size_t idx)
            -loadNextLevel()
        }

        class GameView {
            -RenderWindow& window_
            -AssetLoader* assets_
            +GameView(RenderWindow& window, AssetLoader* assets)
            +render(Board& board)
            +clear()
            +display()
            +renderBackground(Texture& tex, Board& board)
            -drawEntity(Entity* entity)
        }

        class AssetLoader {
            -string assetsDir_
            -Texture characterTexture_
            -Texture tiledTexture_
            -Texture staticTexture_
            -Texture textTexture_
            -vector~Sprite~ sprites_
            +AssetLoader(string assetsDir)
            +loadAssets() bool
            +getSprite(EntityType type) Sprite&
            +getBackgroundGrass() Texture&
            +getBackgroundSand() Texture&
            -loadTextures() bool
            -loadSingleTexture(string path, Texture& tex) bool
        }

        class SpriteRegistry {
            +getSpriteDefinitions()$ vector~SpriteDefinition~
            +findSpriteDefinition(EntityType type)$ SpriteDefinition*
        }
    }

    %% ============================================
    %% PACKAGE: Controller
    %% ============================================
    namespace Controller {
        class GameController {
            -vector~Entity*~ controlled_
            -Board& board_
            -GameState& game_state_
            +GameController(Board& board, GameState& gameState)
            +setControlledEntity(Entity& entity)
            +setControlledEntities(vector~Entity*~ entities)
            +addControlledEntity(Entity& entity)
            +clearControlledEntities()
            +onKey(int keyCode)
            +loadLevel(string filepath, Board& board)
        }
    }

    %% ============================================
    %% PACKAGE: Utils
    %% ============================================
    namespace Utils {
        class LevelLoader {
            +loadFromFile(string filepath)$ Board
            -loadFromJson(string jsonString)$ Board
        }

        class Helpers {
            +calculateNextPosition(Position pos, Direction dir)$ Position
            +determineInteraction(PropertyType p1, PropertyType p2)$ InteractionResult
        }

        class Logger {
            +log(LogLevel level, string message)$
        }

        class EntityRegistry {
            +getModelEntityDefinitions()$ vector~ModelEntityDefinition~
            +findModelDefinitionByName(string name)$ ModelEntityDefinition*
        }
    }

    %% ============================================
    %% RELATIONSHIPS: Model Internal
    %% ============================================
    Board "1" *-- "1" EntityManager : contains
    EntityManager "1" o-- "*" Entity : manages
    Entity "1" *-- "1" Position : has
    PushSystem ..> Board : uses
    PushSystem ..> Entity : uses

    %% ============================================
    %% RELATIONSHIPS: View Internal
    %% ============================================
    Application "1" *-- "1" GameView : contains
    Application "1" *-- "1" AssetLoader : contains
    GameView ..> AssetLoader : uses
    AssetLoader ..> SpriteRegistry : uses

    %% ============================================
    %% RELATIONSHIPS: MVC Interactions
    %% ============================================
    Application "1" *-- "1" Board : owns
    Application "1" *-- "1" GameState : owns
    Application "1" *-- "1" GameController : owns

    GameController --> Board : modifies
    GameController --> GameState : modifies
    GameController ..> LevelLoader : uses

    GameView --> Board : reads
    GameView --> Entity : renders

    %% ============================================
    %% RELATIONSHIPS: Utils Dependencies
    %% ============================================
    LevelLoader ..> Board : creates
    LevelLoader ..> Entity : creates
    LevelLoader ..> EntityRegistry : uses
    EntityManager ..> Helpers : uses
    PushSystem ..> Helpers : uses
```

## Package Descriptions

### Model
Contains the core game logic and data structures:
- **Board**: The game grid that holds all entities
- **Entity**: Base class for all game objects (Baba, walls, flags, text blocks, etc.)
- **EntityManager**: Manages entity lifecycle, rule processing, and interactions
- **Position**: 2D coordinate representation
- **GameState**: Tracks current game state (playing, paused, quit)
- **PushSystem**: Handles push chain logic

### View (UI)
Handles all rendering and asset management:
- **Application**: Main application entry point, owns all major components
- **GameView**: Renders the game board and entities
- **AssetLoader**: Loads and manages sprites and textures
- **SpriteRegistry**: Maps entity types to sprite definitions

### Controller
Handles user input and game flow:
- **GameController**: Processes keyboard input, moves entities, loads levels

### Utils
Helper utilities:
- **LevelLoader**: Parses JSON level files
- **Helpers**: Position calculations and interaction logic
- **Logger**: Debug logging
- **EntityRegistry**: Maps JSON identifiers to entity types
