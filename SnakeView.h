#ifndef SNAKE_SNAKEVIEW_H
#define SNAKE_SNAKEVIEW_H
#include "SnakeModel.h"
#include <SFML/Graphics.hpp>


class SnakeView {
SnakeModel &model;
sf::Vector2i &screen_size;
sf::RectangleShape back, back_end;
sf::Texture background, background_end, head, body, body2, apple;
int offset_x, offset_y;
sf::Text text;
sf::Font font;


public:
    SnakeView(SnakeModel &m, sf::Vector2i &ssize);
    void draw(sf::RenderWindow& win);
    void drawEnd(sf::RenderWindow& win, std::vector <sf::Vector2f>& s, sf::Time &time);

};


#endif //SNAKE_SNAKEVIEW_H
