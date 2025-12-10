#include "UI/MenuView.hpp"

#include "Utils/Constants.hpp"

namespace ui {

MenuView::MenuView(sf::RenderWindow& window, sf::Font& font)
    : window_(window), font_(font), selectedItemIndex_(0) {
  // Do not initialize text objects here - wait for init()
}

void MenuView::init() {
  title_.setFont(font_);
  title_.setString(constants::APP_NAME);
  title_.setCharacterSize(constants::TITLE_FONT_SIZE);
  title_.setFillColor(sf::Color::White);
  title_.setStyle(sf::Text::Bold);
  sf::FloatRect titleBounds = title_.getLocalBounds();
  title_.setOrigin(titleBounds.width / 2.f, titleBounds.height / 2.f);
  title_.setPosition(constants::WINDOW_WIDTH / 2.f,
                     constants::WINDOW_HEIGHT / 4.f);

  const std::vector<std::string>& itemStrings = constants::MENU_ITEMS;
  for (size_t i = 0; i < itemStrings.size(); ++i) {
    sf::Text item;
    item.setFont(font_);
    item.setString(itemStrings[i]);
    item.setCharacterSize(48);
    item.setFillColor(sf::Color::White);
    sf::FloatRect itemBounds = item.getLocalBounds();
    item.setOrigin(itemBounds.width / 2.f, itemBounds.height / 2.f);
    item.setPosition(constants::WINDOW_WIDTH / 2.f,
                     constants::WINDOW_HEIGHT / 2.f + i * 80);
    items_.push_back(item);
  }
}

void MenuView::draw() {
  window_.draw(title_);
  for (size_t i = 0; i < items_.size(); ++i) {
    if (static_cast<int>(i) == selectedItemIndex_) {
      items_[i].setFillColor(sf::Color::Red);
    } else {
      items_[i].setFillColor(sf::Color::White);
    }
    window_.draw(items_[i]);
  }
}

void MenuView::handleEvent(const sf::Event& event) {
  if (event.type == sf::Event::KeyPressed) {
    if (event.key.code == sf::Keyboard::Up) {
      updateSelection(-1);
    } else if (event.key.code == sf::Keyboard::Down) {
      updateSelection(1);
    }
  }
}

void MenuView::updateSelection(int direction) {
  int size = static_cast<int>(items_.size());  // static cast pour gagner quelqule octets
  selectedItemIndex_ = (selectedItemIndex_ + direction + size) % size;
}

int MenuView::getSelectedItemIndex() const { return selectedItemIndex_; }

void MenuView::resetSelection() { selectedItemIndex_ = 0; }

}  // namespace ui
