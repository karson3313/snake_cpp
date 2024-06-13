#include <iostream>
#include <SFML/System/Clock.hpp>
#include <cassert>
#include <SFML/Graphics.hpp>
#include "SnakeModel.h"
#include "SnakeManager.h"

void testSnake(SnakeModel &model)
{
    model.debug_display();
    assert(model.getState() == ALIVE);
    model.turn(RIGHT);
    model.update();
    model.turn(DOWN);
    model.update();
    model.update();
    assert(model.getState() == ALIVE);
    model.turn(LEFT);
    model.update();
    model.turn(UP);
    model.update();
    model.turn(RIGHT);
    model.update();
    model.debug_display();
    assert(model.getState() == DEAD);
}

void testClock(sf::Vector2i &screen_size)
{
    SnakeModel model(screen_size, 4, 200);
    sf::Clock clock;
    sf::Time time;
    while(model.getState() == ALIVE){
        time = clock.getElapsedTime();
        if(time.asMilliseconds() >= model.getSpeed()) {
            std::cout << time.asMilliseconds() << std::endl;
            //model.debug_display();
            model.update();
            clock.restart();
        }
    }
}

int main()
{
    sf::Vector2i screen_size {1000, 700};
    sf::RenderWindow window(sf::VideoMode(screen_size.x, screen_size.y), "Snake");
    window.setVerticalSyncEnabled(false);
    window.setFramerateLimit(30);
//    SnakeModel model(screen_size, 4, 200);
//    testSnake(model);
//    testClock(screen_size);
    SnakeManager game (window);
    game.startGame();
    return 0;
}
