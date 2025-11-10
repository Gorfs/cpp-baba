#include <SFML/Graphics.hpp>
#include <SFML/Config.hpp>
static_assert(SFML_VERSION_MAJOR == 2, "This project expects SFML 2.x headers");
#include "View/GameView.hpp"

GameView::GameView()
    : mWindow(sf::VideoMode(800, 600), "SFML Quickstart")
{}

void GameView::run(){
    sf::CircleShape shape(100.f);
    shape.setFillColor(sf::Color::Green);

    while (mWindow.isOpen())
    {
        sf::Event event;
        while (mWindow.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                mWindow.close();
        }

        mWindow.clear();
        mWindow.draw(shape);
        mWindow.display();
    }
}