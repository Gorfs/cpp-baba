#ifndef GAMEVIEW_HPP
#define GAMEVIEW_HPP

#include <SFML/Graphics.hpp>

class GameView {
public:
    GameView();
    void run();

private:
    sf::RenderWindow mWindow; 
};

#endif 
