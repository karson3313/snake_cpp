//
// Created by c on 4/24/24.
//

#ifndef SNAKE_MODEL_H
#define SNAKE_MODEL_H
#include <vector>

enum SnakeDirection  { LEFT, RIGHT, UP, DOWN };

struct Position{
    int row;
    int col;
};

struct Snake{
    int length;
    int speed;
    SnakeDirection direction;
    std::vector <Position>;
};

class Model {

};


#endif //SNAKE_MODEL_H
