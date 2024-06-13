#include "SnakeManager.h"
#include "SnakeModel.h"
#include "SnakeView.h"
#include "SnakeController.h"
SnakeManager::SnakeManager(sf::RenderWindow &win) : window(win) {
    screen_size.x = 1000;
    screen_size.y = 700;
    st.setSize(sf::Vector2f(float(screen_size.x), float(screen_size.y)));
    start.loadFromFile("../start.png"); //source: Canva.com
    st.setTexture(&start);
    readScores(scores);
}

void SnakeManager::startGame() {
    window.draw(st);
    window.display();
    while (window.isOpen())
    {
        sf::Event event{};
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.x >= 160 && event.mouseButton.x <= 350 && event.mouseButton.y >= 320 &&
                    event.mouseButton.y <= 400) {
                    manageGameplay(4, 200);
                }
                else if (event.mouseButton.x >= 410 && event.mouseButton.x <= 620 && event.mouseButton.y >= 320 &&
                         event.mouseButton.y <= 400) {
                    manageGameplay(6, 150);
                }
                else if (event.mouseButton.x >= 690 && event.mouseButton.x <= 880 && event.mouseButton.y >= 320 &&
                         event.mouseButton.y <= 400) {
                    manageGameplay(8, 100);
                }
            }
        }
    }
}

void SnakeManager::manageGameplay(int l, int s) {
    SnakeModel model(screen_size, l, s);
    SnakeView view(model, screen_size);
    sf::Clock clock, clock2;
    sf::Time time, time_temp;
    while (window.isOpen())
    {
        sf::Event event{};
        SnakeController controller(model, event);
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
            controller.play();
        }
        if(model.getState() == ALIVE){
            time_temp = clock.getElapsedTime();
            if(time_temp.asMilliseconds() >= model.getSpeed()) {
                window.clear();
                view.draw(window);
                window.display();
                model.update();
                clock.restart();
            }
        }
        else if (model.getState() == DEAD && stop==0){
            time_temp = clock.getElapsedTime();
            time = clock2.getElapsedTime();
            if(time_temp.asMilliseconds() >= 500) {
                window.clear();
                view.drawEnd(window, scores, time);
                window.display();
                stop++;
            }
        }
    }
    saveScores(model, scores, time);
}

void SnakeManager::readScores(std::vector<sf::Vector2f> &scores) {
    float length, time_score;
    std::ifstream read("../scores.txt");
    if(read.is_open()){
        while(read>>length>>time_score){
            scores.emplace_back(length, time_score);
            //std::cout << length << " " << time_score << std::endl;
        }
        read.close();
    }
}

void SnakeManager::saveScores(SnakeModel &model, std::vector <sf::Vector2f> &scores, sf::Time time) {
    if (model.getState() == DEAD){
        scores.emplace_back(model.getFoodEaten(), time.asSeconds());
        std::sort(scores.begin(), scores.end(), [](auto &left, auto &right) { // source:https://forum.operiada.pl/question/909/jak-posortowac-wektor-par-na-podstawie-drugiego-elementu-pary
            if(left.x==right.x)
                return left.y < right.y;
            return left.x > right.x;
        });
        scores.pop_back();
        std::ofstream save("../scores.txt", std::ios_base::trunc);
        for(int i = 0; i < 10; ++i ){
            save << scores[i].x << " " << scores[i].y << std::endl;
        }
        save.close();
    }
}