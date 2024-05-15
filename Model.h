//
// Created by c on 4/24/24.
//

#ifndef SNAKE_MODEL_H
#define SNAKE_MODEL_H
#include <vector>
#include <SFML/System/Vector2.hpp>

enum SnakeDirection  { LEFT, RIGHT, UP, DOWN };
struct Snake{
    int length;
    int size;
    int speed;
    SnakeDirection direction;
    std::vector <sf::Vector2i> position;
};

class Model {
    Snake &snake;
public:
    explicit Model(Snake &s);
    void move(SnakeDirection direction);
    int getLength() const;
    int getSize() const;
    std::vector<sf::Vector2i> getPosition();
};


#endif //SNAKE_MODEL_H
