#include "SnakeController.h"
#include <iostream>

SnakeController::SnakeController(SnakeModel &m, sf::Event &e) : model(m), event(e)
{

}

void SnakeController::play()
{
    if (event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Right)
            model.turn(RIGHT);

        else if (event.key.code == sf::Keyboard::Left)
            model.turn(LEFT);

        else if (event.key.code == sf::Keyboard::Up)
            model.turn(UP);

        else if (event.key.code == sf::Keyboard::Down)
            model.turn(DOWN);

    }
}