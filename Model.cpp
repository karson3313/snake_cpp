#include "Model.h"

Model::Model(Snake snake){
    snake.length = 4;
    snake.size = 20;
    snake.speed = 1;
    snake.direction = RIGHT;
    snake.position.resize(6);


};

void Model::move(SnakeDirection direction) {

    
}

int Model::getSize() const {
    return snake.size;
}

int Model::getLength() const {
    return snake.length;
}
