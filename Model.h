//
// Created by c on 4/24/24.
//

#ifndef SNAKE_MODEL_H
#define SNAKE_MODEL_H
#include <vector>

enum SnakeDirection  { LEFT, RIGHT, UP, DOWN };

struct SnakePosition{
    int row;
    int col;
};

struct Snake{
    int length;
    int size;
    int speed;
    SnakeDirection direction;
    std::vector <SnakePosition> position;
};

class Model {
    Snake snake;
    SnakePosition pos;

public:
    Model(Snake snake, SnakePosition pos);
    void move(SnakeDirection direction);

};


#endif //SNAKE_MODEL_H
