#ifndef SNAKE_SNAKEMODEL_H
#define SNAKE_SNAKEMODEL_H
#include <vector>
#include <SFML/System/Vector2.hpp>

enum SnakeDirection  { LEFT, RIGHT, UP, DOWN };
enum SnakeState  { ALIVE, DEAD };

class SnakeModel {
    int length;
    int size;
    int speed;
    int food_eaten;
    SnakeDirection direction;
    SnakeState state;
    std::vector <sf::Vector2i> position;
    sf::Vector2i &screen_size;
    sf::Vector2i has_food;
    bool directionChanged;
    bool isCollision(int x, int y);
    bool isOpposite(SnakeDirection dir);
    void placeFood();
    bool ateFood (int x, int y);
public:
    explicit SnakeModel(sf::Vector2i &ssize, int l, int s);
    void debug_display();
    void update();
    void turn (SnakeDirection dir);
    [[nodiscard]] int getLength() const;
    [[nodiscard]] int getSize() const;
    [[nodiscard]] int getSpeed() const;
    [[nodiscard]] int getFoodEaten() const;
    [[nodiscard]] std::vector<sf::Vector2i> getPosition() const;
    [[nodiscard]] sf::Vector2i getFoodPosition() const;
    [[nodiscard]] SnakeState getState() const;
    [[nodiscard]] SnakeDirection getDirection() const;
};


#endif //SNAKE_SNAKEMODEL_H
