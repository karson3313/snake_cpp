#include "SnakeView.h"

SnakeView::SnakeView(SnakeModel &m, sf::Vector2i &ssize) : model(m), screen_size(ssize)
{
    offset_x = screen_size.x/10;
    offset_y = screen_size.y/10;
    back.setSize(sf::Vector2f(float(screen_size.x - 2*offset_x), float(screen_size.y - 2*offset_y)));
    //back.setFillColor(sf::Color(100, 0, 150));
    back.setPosition(float(offset_x),float(offset_y));
    background.loadFromFile("../snake_back.png"); //source: Canva.com
    back.setTexture(&background);
    head.loadFromFile("../snake_head.png"); //source: Canva.com
    body.loadFromFile("../snake_body.png"); //source: Canva.com
    body2.loadFromFile("../snake_body2.png"); //source: Canva.com
    apple.loadFromFile("../apple.png"); //source: Canva.com

}

void SnakeView::draw(sf::RenderWindow& window)
{
    window.draw(back);
    sf::CircleShape circle(float(model.getSize())/2);
    std::vector<sf::Vector2i> pos = model.getPosition();
    for(int i = 0; i < model.getLength(); ++i){
        if(i == model.getLength()-1)
            circle.setTexture(&head);
        else if (i % 2 == 0)
            circle.setTexture(&body);
        else
            circle.setTexture(&body2);
        circle.setPosition(float(pos[i].x), float(pos[i].y));
        window.draw(circle);
    }
    circle.setTexture(&apple);
    circle.setPosition(float(model.getFoodPosition().x), float(model.getFoodPosition().y));
    window.draw(circle);
}