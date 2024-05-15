#include "View.h"

View::View(Model &m, sf::Vector2f &ssize) : model(m), screen_size(ssize)
{
    offset_x = 100;
    offset_y = 100;

    tab.append(sf::Vertex(sf::Vector2f(offset_x, offset_y), sf::Color(80,0,150)));
    tab.append(sf::Vertex(sf::Vector2f(ssize.x - offset_x, offset_y), sf::Color(80,0,150)));
    tab.append(sf::Vertex(sf::Vector2f(ssize.x - offset_x, offset_y), sf::Color(80,0,150)));
    tab.append(sf::Vertex(sf::Vector2f(ssize.x - offset_x, ssize.y - offset_y), sf::Color(80,0,150)));
    tab.append(sf::Vertex(sf::Vector2f(ssize.x - offset_x, ssize.y - offset_y), sf::Color(80,0,150)));
    tab.append(sf::Vertex(sf::Vector2f(offset_x, ssize.y - offset_y), sf::Color(80,0,150)));
    tab.append(sf::Vertex(sf::Vector2f(offset_x, ssize.y - offset_y), sf::Color(80,0,150)));
    tab.append(sf::Vertex(sf::Vector2f(offset_x, offset_y), sf::Color(80,0,150)));

}

void View::draw(sf::RenderWindow& window)
{
    window.clear(sf::Color::Black);
    window.draw(tab);
    sf::CircleShape circle(model.getSize());
    circle.setFillColor(sf::Color(100, 250, 50));
    std::vector<sf::Vector2i> pos = model.getPosition();
    for(int x = offset_x; x <= offset_x + model.getLength() * model.getSize(); x+=model.getSize()){
        circle.setPosition(x, screen_size.y/2 - model.getSize()/2);
        window.draw(circle);
    }



}