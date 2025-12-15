#ifndef UI_VICTORYVIEW_HPP
#define UI_VICTORYVIEW_HPP

#include <SFML/Graphics.hpp>
#include <vector>

namespace ui {

/**
 * @class VictoryView
 * @brief Renders and handles victory screen UI.
 *
 * VictoryView provides:
 * - Victory message display
 * - Menu options (Return to Menu, Quit)
 * - Selection highlighting
 * - Keyboard navigation (Up/Down arrows)
 *
 * ## Initialization:
 * - Must call init() after font is loaded
 * - Creates sf::Text objects for title and items
 *
 * ## Selection State:
 * - Tracks selectedItemIndex_ (0-based)
 * - Highlighted item drawn in yellow
 * - Arrow keys cycle through items
 *
 * ## Dependencies:
 * - Non-owning references to window and font
 * - Assumes font remains valid
 */
class VictoryView {
 public:
  /**
   * @brief Constructs VictoryView with window and font references.
   * @param window SFML render window (non-owning).
   * @param font Font for text rendering (non-owning).
   */
  VictoryView(sf::RenderWindow& window, sf::Font& font);

  // Rule of Three: Disable copying (contains sf::Text with internal pointers to font)
  VictoryView(const VictoryView&) = delete;
  VictoryView& operator=(const VictoryView&) = delete;

  /**
   * @brief Initializes text objects after font is loaded.
   * Must be called before draw().
   */
  void init();

  /**
   * @brief Renders victory screen to window.
   */
  void draw();

  /**
   * @brief Handles SFML events (arrow keys for navigation).
   * @param event SFML event to process.
   */
  void handleEvent(const sf::Event& event);

  /**
   * @brief Returns currently selected menu item index.
   * @return 0-based index (0 = Return to Menu, 1 = Quit).
   */
  int getSelectedItemIndex() const;

  /**
   * @brief Resets selection to first item.
   */
  void resetSelection();

 private:
  /**
   * @brief Updates selected item based on navigation direction.
   * @param direction -1 for up, +1 for down.
   */
  void updateSelection(int direction);

  sf::RenderWindow& window_;
  sf::Font& font_;
  sf::Text title_;
  std::vector<sf::Text> menuItems_;
  int selectedItemIndex_;

  static const std::vector<std::string> VICTORY_MENU_ITEMS;
};

}  // namespace ui

#endif  // UI_VICTORYVIEW_HPP
