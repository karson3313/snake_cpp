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
    SnakeModel model(screen_size, 4, 200);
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

void createGame(sf::RenderWindow& window, sf::Vector2i screen_size, int l, int s){
    SnakeModel model(screen_size, l, s);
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

void createWindow(){
    sf::Vector2i screen_size {1000, 700};
    sf::RenderWindow window(sf::VideoMode(screen_size.x, screen_size.y), "Grafika w C++/SFML");
    window.setVerticalSyncEnabled(false);
    window.setFramerateLimit(30);
    sf::RectangleShape st;
    sf::Texture start;
    st.setSize(sf::Vector2f(float(screen_size.x), float(screen_size.y)));
    start.loadFromFile("../start.png"); //source: Canva.com
    st.setTexture(&start);
    window.draw(st);
    window.display();
    while (window.isOpen())
    {
        sf::Event event{};
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.x >= 160 && event.mouseButton.x <= 350 && event.mouseButton.y >= 320 &&
                    event.mouseButton.y <= 400) {
                    createGame(window, screen_size, 4, 200);
                }
                else if (event.mouseButton.x >= 410 && event.mouseButton.x <= 620 && event.mouseButton.y >= 320 &&
                         event.mouseButton.y <= 400) {
                    createGame(window, screen_size, 6, 150);
                }
                else if (event.mouseButton.x >= 690 && event.mouseButton.x <= 880 && event.mouseButton.y >= 320 &&
                         event.mouseButton.y <= 400) {
                    createGame(window, screen_size, 8, 100);
                }
            }
        }

    }
}

int main()
{
    createWindow();

//    SnakeModel model(screen_size);
//    testSnake(model);
    //testClock(screen_size);

    return 0;
}
