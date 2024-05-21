#include <iostream>
#include <SFML/System/Clock.hpp>
#include <cassert>
#include <SFML/Graphics.hpp>
#include "SnakeModel.h"
#include "SnakeController.h"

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
    SnakeModel model(screen_size);
    sf::Clock clock;
    sf::Time time;
    while(model.getState() == ALIVE){
        time = clock.getElapsedTime();
        if(time.asMilliseconds() >= model.getSpeed()) {
            std::cout << time.asMilliseconds() << std::endl;
            model.debug_display();
            model.update();
            clock.restart();
        }
    }
}

void createWindow(sf::RenderWindow& window, sf::Vector2i screen_size){
    SnakeModel model(screen_size);
    SnakeView view(model, screen_size);
    sf::Clock clock;
    sf::Time time;
    while (window.isOpen())
    {
        sf::Event event{};
        SnakeController controller(model, event);
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
            else if (event.type == sf::Event::KeyPressed) {

                if (event.key.code == sf::Keyboard::Enter)
                    createWindow(window, screen_size);
            }
            controller.play();
        }
        if(model.getState() == ALIVE){
            time = clock.getElapsedTime();
            if(time.asMilliseconds() % model.getSpeed() == 0) {
                window.clear();
                view.draw(window);
                window.display();
                model.update();
            }
        }
    }
}

int main()
{
   sf::Vector2i screen_size {1000, 800};
    sf::RenderWindow window(sf::VideoMode(screen_size.x, screen_size.y), "Grafika w C++/SFML");
    window.setVerticalSyncEnabled(false);
    window.setFramerateLimit(30);
    createWindow(window, screen_size);
//    SnakeModel model(screen_size);
//    testSnake(model);
    //testClock(screen_size);

    return 0;
}
