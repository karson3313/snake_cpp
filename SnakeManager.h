#ifndef SNAKE_SNAKEMANAGER_H
#define SNAKE_SNAKEMANAGER_H
#include <iostream>
#include <SFML/System/Clock.hpp>
#include <cassert>
#include <SFML/Graphics.hpp>
#include "SnakeModel.h"
#include "SnakeController.h"
#include <fstream>

class SnakeManager {
    sf::Vector2i screen_size;
    sf::RenderWindow &window;
    sf::RectangleShape st;
    sf::Texture start;
    std::vector <sf::Vector2f> scores;
    int stop = 0;
public:
    explicit SnakeManager(sf::RenderWindow& win);
    void startGame();
    void manageGameplay(int l, int s);
    static void readScores(std::vector<sf::Vector2f> &scores);
    static void saveScores(SnakeModel &model, std::vector<sf::Vector2f> &scores, sf::Time time);
};


#endif //SNAKE_SNAKEMANAGER_H
