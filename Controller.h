#ifndef SNAKE_CONTROLLER_H
#define SNAKE_CONTROLLER_H
#include "View.h"


class Controller {
    Model &model;
    View &view;
    sf::Event &event;
public:
    Controller(Model &m, View &v, sf::Event &e);
    void play();
};


#endif //SNAKE_CONTROLLER_H
