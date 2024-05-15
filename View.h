#ifndef SNAKE_VIEW_H
#define SNAKE_VIEW_H
#include "Model.h"
#include <SFML/Graphics.hpp>


class View {
Model &model;
sf::Vector2f &screen_size;
sf::VertexArray tab {sf:: Lines};
sf::RectangleShape back;
float offset_x, offset_y;

public:
    View(Model &m, sf::Vector2f &ssize);
    void draw(sf::RenderWindow& win);

};


#endif //SNAKE_VIEW_H
