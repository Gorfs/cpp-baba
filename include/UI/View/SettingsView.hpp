#ifndef UI_SETTINGSVIEW_HPP
#define UI_SETTINGSVIEW_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include "Model/manager/GameManager.hpp"

namespace ui {

class SettingsView {
 public:
  SettingsView(sf::RenderWindow& window, sf::Font& font, model::GameManager& gameManager);

  SettingsView(const SettingsView&) = delete;
  SettingsView& operator=(const SettingsView&) = delete;

  void init();
  void draw();
  void handleEvent(const sf::Event& event);

  int getSelectedItemIndex() const;
  void resetSelection();
  void updateMenuText();

 private:
  sf::RenderWindow& window_;
  sf::Font& font_;
  model::GameManager& gameManager_;
  sf::Text title_;
  std::vector<sf::Text> items_;
  int selectedItemIndex_;

  void updateSelection(int direction);
};

}  // namespace ui

#endif  // UI_SETTINGSVIEW_HPP

