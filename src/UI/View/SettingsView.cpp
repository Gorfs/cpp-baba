#include "UI/View/SettingsView.hpp"
#include "Utils/Constants.hpp"

namespace ui {

SettingsView::SettingsView(sf::RenderWindow& window, sf::Font& font, model::GameManager& gameManager)
    : window_(window), font_(font), gameManager_(gameManager), selectedItemIndex_(0) {}

void SettingsView::init() {
  title_.setFont(font_);
  title_.setString("Settings");
  title_.setCharacterSize(constants::TITLE_FONT_SIZE);
  title_.setFillColor(sf::Color::White);

  // Center title
  sf::FloatRect textRect = title_.getLocalBounds();
  title_.setOrigin(textRect.left + textRect.width / 2.0f,
                   textRect.top + textRect.height / 2.0f);
  title_.setPosition(window_.getSize().x / 2.0f, window_.getSize().y / 4.0f);

  items_.resize(2); // Background toggle, Back

  for (int i = 0; i < 2; ++i) {
    items_[i].setFont(font_);
    items_[i].setCharacterSize(30);
    items_[i].setFillColor(sf::Color::White);
  }

  updateMenuText();
}

void SettingsView::updateMenuText() {
  std::string bgText = "Background: ";
  bgText += gameManager_.isBackgroundEnabled() ? "ON" : "OFF";
  items_[0].setString(bgText);
  items_[1].setString("Back");

  // Position items
  for (int i = 0; i < 2; ++i) {
    sf::FloatRect rect = items_[i].getLocalBounds();
    items_[i].setOrigin(rect.left + rect.width / 2.0f,
                        rect.top + rect.height / 2.0f);
    items_[i].setPosition(window_.getSize().x / 2.0f,
                          window_.getSize().y / 2.0f + i * 50);
  }
}

void SettingsView::draw() {
  window_.draw(title_);
  for (size_t i = 0; i < items_.size(); ++i) {
    if (i == selectedItemIndex_) {
      items_[i].setFillColor(sf::Color::Red);
    } else {
      items_[i].setFillColor(sf::Color::White);
    }
    window_.draw(items_[i]);
  }
}

void SettingsView::handleEvent(const sf::Event& event) {
  if (event.type == sf::Event::KeyPressed) {
    if (event.key.code == sf::Keyboard::Up) {
      updateSelection(-1);
    } else if (event.key.code == sf::Keyboard::Down) {
      updateSelection(1);
    }
  }
}

void SettingsView::updateSelection(int direction) {
  selectedItemIndex_ += direction;
  if (selectedItemIndex_ < 0) selectedItemIndex_ = items_.size() - 1;
  if (selectedItemIndex_ >= items_.size()) selectedItemIndex_ = 0;
}

int SettingsView::getSelectedItemIndex() const {
    return selectedItemIndex_;
}

void SettingsView::resetSelection() {
    selectedItemIndex_ = 0;
    updateMenuText();
}

}  // namespace ui

