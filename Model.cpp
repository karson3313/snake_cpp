#include "Model.h"

Model::Model(Snake &s): snake(s)
{
    snake.length = 4;
    snake.size = 20;
    snake.speed = 1;
    snake.direction = RIGHT;
    snake.position.resize(4);
    sf::Vector2i elem;
    for(int temp = 200; temp <= 200 + snake.length * snake.size; temp+=snake.size){
        elem.x = temp;
        elem.y = temp;
        snake.position.push_back(elem);
    }
};

void Model::move(SnakeDirection direction)
{

    
}

int Model::getSize() const
{
    return snake.size;
}

int Model::getLength() const
{
    return snake.length;
}

std::vector<sf::Vector2i> Model::getPosition()
{
    return snake.position;
}
