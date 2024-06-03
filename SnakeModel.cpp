#include "SnakeModel.h"
#include <iostream>
#include <random>

SnakeModel::SnakeModel(sf::Vector2i &ssize, int l, int s): screen_size(ssize)
{
    length = l;
    size = 40;
    speed = s;
    direction = RIGHT;
    state = ALIVE;
    food_eaten = 0;
    directionChanged = false;
    for(int temp = screen_size.x/10; temp < screen_size.x/10 + length * size; temp+=size)
        position.emplace_back(temp, screen_size.y/2);
    placeFood();
}

void SnakeModel::debug_display() {
    for(int row = 0; row < screen_size.y/10; row += size/10){
        for(int col = 0; col < screen_size.x/10; col += size/10){
                if(isCollision(col*10, row*10)) {
                    if(position[length-1].x == col*10 &&  position[length-1].y == row*10)
                        std::cout << "G";
                    else
                        std::cout << "o";
                }
                else if (has_food.x == col*10 &&  has_food.y == row*10)
                    std::cout << "F";
                else
                    std::cout << ".";
        }
        std::cout << ' ' << std::endl;
    }
    std::cout << ' ' << std::endl;
}

bool SnakeModel::isCollision(int x, int y)
{
    for(int i = 0; i < length; ++i){
        if(position[i].x == x && position[i].y == y)
            return true;
    }
    if(x == screen_size.x/10 - size || x == screen_size.x - screen_size.x/10 || y == screen_size.y/10 - size || y == screen_size.y - screen_size.y/10)
        return true;
    return false;
}

void SnakeModel::update()
{
    int x = position[length - 1].x;
    int y = position[length - 1].y;
    directionChanged = false;
    if(state == ALIVE) {
        switch (direction) {
            case RIGHT:
                x += size;
                break;
            case LEFT:
                x -= size;
                break;
            case UP:
                y -= size;
                break;
            case DOWN:
                y += size;
                break;
            default:
                break;
        }
        if (isCollision(x, y)) {
            state = DEAD;
            return;
        }
        position.emplace_back(x,y);
        if (!ateFood(x, y))
            position.erase(position.begin());
        else
            length++;
    }
}

void SnakeModel::placeFood()
{
    std::random_device random;
    std::mt19937 generator(random());
    do {
        std::uniform_int_distribution<> distribution_w(0, (screen_size.x - 2 * screen_size.x / 10 - size) / size);
        std::uniform_int_distribution<> distribution_h(0, (screen_size.y - 2 * screen_size.y / 10 - size) / size);

        has_food.x = distribution_w(generator) * size + screen_size.x / 10;
        has_food.y = distribution_h(generator) * size + screen_size.y / 10;
    } while(isCollision(has_food.x, has_food.y));
}

bool SnakeModel::isOpposite(SnakeDirection dir)
{
    if(dir == LEFT && direction == RIGHT)
        return true;
    if(dir == RIGHT && direction == LEFT)
        return true;
    if(dir == UP && direction == DOWN)
        return true;
    if(dir == DOWN && direction == UP)
        return true;
    return false;
}

void SnakeModel::turn(SnakeDirection dir) {
    if (!directionChanged) {
        if (state == ALIVE && !isOpposite(dir) && direction != dir)
            direction = dir;
        directionChanged = true;
    }
}

bool SnakeModel::ateFood(int x, int y){
    if (x == has_food.x && y == has_food.y) {
        food_eaten++;
        placeFood();
        if (food_eaten > 0 && food_eaten % 2 == 0 && speed >= 10)
            speed -= 10;
        return true;
    }
    return false;
}

int SnakeModel::getSize() const
{
    return size;
}

int SnakeModel::getLength() const
{
    return length;
}

std::vector<sf::Vector2i> SnakeModel::getPosition() const
{
    return position;
}

SnakeState SnakeModel::getState() const
{
    return state;
}

SnakeDirection SnakeModel::getDirection() const
{
    return direction;
}

int SnakeModel::getSpeed() const
{
    return speed;
}

sf::Vector2i SnakeModel::getFoodPosition() const
{
    return has_food;
}

int SnakeModel::getFoodEaten() const
{
    return food_eaten;
}
