#ifndef UI_APPLICATION_HPP
#define UI_APPLICATION_HPP

#include <SFML/Graphics.hpp>

#include "Controller/GameController.hpp"
#include "../Model/manager/GameManager.hpp"
#include "../Model/IGameObserver.hpp"
#include "UI/Assets/AssetLoader.hpp"
#include "UI/View/GameView.hpp"
#include "UI/View/MenuView.hpp"
#include "UI/View/Renderer.hpp"
#include "UI/Input/InputMapper.hpp"

namespace ui {

class Application : public model::IGameObserver {
public:
  Application();
  ~Application();
  int run();
  Application(const Application &) = delete;
  Application &operator=(const Application &) = delete;

  // IGameObserver implementation
  void onGameStateChanged() override;

private:
  sf::RenderWindow window_;
  model::GameManager gameManager_;
  controller::GameController controller_;
  ui::AssetLoader assets_;
  sf::Font pauseFont_;  // Must be before menuView_ and renderer_
  ui::GameView gameView_;
  ui::MenuView menuView_;
  ui::Renderer renderer_;

  void handleEvents();
  void handleMenuEvent(const sf::Event &event);
  void update();
  void render();
};

} // namespace ui

#endif // UI_APPLICATION_HPP
