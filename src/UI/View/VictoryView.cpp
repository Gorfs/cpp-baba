#include "UI/View/VictoryView.hpp"

#include "Utils/Constants.hpp"

namespace ui {

const std::vector<std::string> VictoryView::VICTORY_MENU_ITEMS = {
    "Return to Menu", "Quit"};

VictoryView::VictoryView(sf::RenderWindow& window, sf::Font& font)
    : window_(window), font_(font), selectedItemIndex_(0) {}

void VictoryView::init() {
  title_.setFont(font_);
  title_.setString("Congratulations!\nYou completed all levels!");
  title_.setCharacterSize(48);
  title_.setFillColor(sf::Color::Yellow);
  title_.setStyle(sf::Text::Bold);
  sf::FloatRect titleBounds = title_.getLocalBounds();
  title_.setOrigin(titleBounds.width / 2.f, titleBounds.height / 2.f);
  title_.setPosition(constants::WINDOW_WIDTH / 2.f,
                     constants::WINDOW_HEIGHT / 3.f);

  menuItems_.clear();
  float startY = constants::WINDOW_HEIGHT / 2.f;
  float spacing = 60.f;

  for (size_t i = 0; i < VICTORY_MENU_ITEMS.size(); ++i) {
    sf::Text item;
    item.setFont(font_);
    item.setString(VICTORY_MENU_ITEMS[i]);
    item.setCharacterSize(32);
    item.setFillColor(i == 0 ? sf::Color::Yellow : sf::Color::White);
    sf::FloatRect bounds = item.getLocalBounds();
    item.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
    item.setPosition(constants::WINDOW_WIDTH / 2.f, startY + i * spacing);
    menuItems_.push_back(item);
  }
}

void VictoryView::draw() {
  window_.draw(title_);
  for (const sf::Text& item : menuItems_) {
    window_.draw(item);
  }
}

void VictoryView::handleEvent(const sf::Event& event) {
  if (event.type == sf::Event::KeyPressed) {
    if (event.key.code == sf::Keyboard::Down) {
      updateSelection(1);
    } else if (event.key.code == sf::Keyboard::Up) {
      updateSelection(-1);
    }
  }
}

void VictoryView::updateSelection(int direction) {
  menuItems_[selectedItemIndex_].setFillColor(sf::Color::White);
  selectedItemIndex_ = (selectedItemIndex_ + direction + static_cast<int>(menuItems_.size())) % static_cast<int>(menuItems_.size());
  menuItems_[selectedItemIndex_].setFillColor(sf::Color::Yellow);
}

int VictoryView::getSelectedItemIndex() const { return selectedItemIndex_; }

void VictoryView::resetSelection() { selectedItemIndex_ = 0; }

}  // namespace ui
