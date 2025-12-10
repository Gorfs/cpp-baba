#ifndef UI_MENUVIEW_HPP
#define UI_MENUVIEW_HPP

#include <SFML/Graphics.hpp>
#include <vector>

namespace ui {

class MenuView {
 public:
  MenuView(sf::RenderWindow& window, sf::Font& font);

  void init();  // Initialize after font is loaded
  void draw();
  void handleEvent(const sf::Event& event);
  int getSelectedItemIndex() const;
  void resetSelection();

 private:
  sf::RenderWindow& window_;
  sf::Font& font_;
  sf::Text title_;
  std::vector<sf::Text> items_;
  int selectedItemIndex_;

  void updateSelection(int direction);
};

}  // namespace ui

#endif  // UI_MENUVIEW_HPP
