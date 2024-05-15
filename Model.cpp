#include "Model.h"

Model::Model(Snake snake, SnakePosition pos){
    snake.length = 4;
    snake.size = 40;
    snake.speed = 1;
    snake.direction = RIGHT;
    snake.position.resize(6);
    pos.row = 400;
    for(int c = 0; c <= snake.length * snake.size; ++c){
        pos.col = c;
        snake.position.push_back(pos);
    }
};

void Model::move(SnakeDirection direction) {
    auto head = snake.position.begin();
    
}