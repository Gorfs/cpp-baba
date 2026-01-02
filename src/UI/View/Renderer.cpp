#include "UI/View/Renderer.hpp"
#include "Utils/Constants.hpp"

namespace ui {

Renderer::Renderer(sf::RenderWindow& window, GameView& gameView, MenuView& menuView, VictoryView& victoryView, SettingsView& settingsView, sf::Font& pauseFont)
    : window_(window), gameView_(gameView), menuView_(menuView), victoryView_(victoryView), settingsView_(settingsView), pauseFont_(pauseFont) {}

void Renderer::renderMenu() {
  window_.clear();
  menuView_.draw();
  window_.display();
}

void Renderer::renderGame(const model::GameRenderData& renderData) {
  window_.clear();
  gameView_.render(renderData);
  window_.display();
}

void Renderer::renderPausedGame(const model::GameRenderData& renderData) {
  window_.clear();
  gameView_.render(renderData);
  drawPauseOverlay();
  window_.display();
}

void Renderer::renderVictory() {
  window_.clear();
  victoryView_.draw();
  window_.display();
}

void Renderer::renderSettings() {
  window_.clear();
  settingsView_.draw();
  window_.display();
}

void Renderer::drawPauseOverlay() {
  sf::RectangleShape overlay(
      sf::Vector2f(constants::WINDOW_WIDTH, constants::WINDOW_HEIGHT));
  overlay.setFillColor(sf::Color(0, 0, 0, 150));
  window_.draw(overlay);

  sf::Text pauseText;
  pauseText.setFont(pauseFont_);
  pauseText.setString("PAUSED");
  pauseText.setCharacterSize(72);
  pauseText.setFillColor(sf::Color::White);
  pauseText.setStyle(sf::Text::Bold);

  sf::FloatRect textBounds = pauseText.getLocalBounds();
  pauseText.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
  pauseText.setPosition(constants::WINDOW_WIDTH / 2.f,
                        constants::WINDOW_HEIGHT / 2.f);

  window_.draw(pauseText);

  sf::Text instructionText;
  instructionText.setFont(pauseFont_);
  instructionText.setString("Press P or ESC to resume");
  instructionText.setCharacterSize(24);
  instructionText.setFillColor(sf::Color::White);

  sf::FloatRect instrBounds = instructionText.getLocalBounds();
  instructionText.setOrigin(instrBounds.width / 2.f, instrBounds.height / 2.f);
  instructionText.setPosition(constants::WINDOW_WIDTH / 2.f,
                              constants::WINDOW_HEIGHT / 2.f + 80.f);

  window_.draw(instructionText);
}

}  // namespace ui
