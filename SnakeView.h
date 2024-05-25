#ifndef SNAKE_SNAKEVIEW_H
#define SNAKE_SNAKEVIEW_H
#include "SnakeModel.h"
#include <SFML/Graphics.hpp>


class SnakeView {
SnakeModel &model;
sf::Vector2i &screen_size;
sf::RectangleShape back;
sf::Texture background, head, body, body2, apple;
int offset_x, offset_y;
sf::Text text;
sf::Font font;


public:
    SnakeView(SnakeModel &m, sf::Vector2i &ssize);
    void draw(sf::RenderWindow& win);

};


#endif //SNAKE_SNAKEVIEW_H
