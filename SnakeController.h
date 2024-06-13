#ifndef SNAKE_SNAKECONTROLLER_H
#define SNAKE_SNAKECONTROLLER_H
#include "SnakeView.h"


class SnakeController {
    SnakeModel &model;
    sf::Event &event;
    sf::Clock clock, clock2;
    sf::Time time, time_temp;
public:
    SnakeController(SnakeModel &m, sf::Event &e);
    void play();
};


#endif //SNAKE_SNAKECONTROLLER_H
