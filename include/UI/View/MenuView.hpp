#ifndef UI_MENUVIEW_HPP
#define UI_MENUVIEW_HPP

#include <SFML/Graphics.hpp>
#include <vector>

namespace ui {

/**
 * @class MenuView
 * @brief Renders and handles main menu UI.
 *
 * MenuView provides:
 * - Title display
 * - Menu items (Play, Options, Quit)
 * - Selection highlighting
 * - Keyboard navigation (Up/Down arrows)
 *
 * ## Initialization:
 * - Must call init() after font is loaded
 * - Creates sf::Text objects for title and items
 *
 * ## Selection State:
 * - Tracks selectedItemIndex_ (0-based)
 * - Highlighted item drawn in red
 * - Arrow keys cycle through items
 *
 * ## Dependencies:
 * - Non-owning references to window and font
 * - Assumes font remains valid
 */
class MenuView {
 public:
  /**
   * @brief Constructs MenuView (does NOT initialize text objects).
   * @param window Render target.
   * @param font Font for text rendering.
   * @warning Must call init() before use.
   */
  MenuView(sf::RenderWindow& window, sf::Font& font);

  // Rule of Three: Disable copying (contains sf::Text with internal pointers to font)
  MenuView(const MenuView&) = delete;
  MenuView& operator=(const MenuView&) = delete;

  /**
   * @brief Initializes text objects (title and items).
   * @note Call after font is loaded.
   */
  void init();

  /**
   * @brief Draws menu to window.
   */
  void draw();

  /**
   * @brief Processes keyboard input for menu navigation.
   * @param event SFML event (KeyPressed).
   */
  void handleEvent(const sf::Event& event);

  /**
   * @brief Returns currently selected menu item index.
   * @return 0 = Play, 1 = Options, 2 = Quit.
   */
  int getSelectedItemIndex() const;

  /**
   * @brief Resets selection to first item.
   */
  void resetSelection();

 private:
  sf::RenderWindow& window_;        ///< Render target
  sf::Font& font_;                  ///< Font for text
  sf::Text title_;                  ///< Title text object
  std::vector<sf::Text> items_;     ///< Menu item text objects
  int selectedItemIndex_;           ///< Currently highlighted item

  /**
   * @brief Updates selection index with wraparound.
   * @param direction +1 for down, -1 for up.
   */
  void updateSelection(int direction);
};

}  // namespace ui

#endif  // UI_MENUVIEW_HPP
