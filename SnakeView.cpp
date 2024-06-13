#include "SnakeView.h"

SnakeView::SnakeView(SnakeModel &m, sf::Vector2i &ssize) : model(m), screen_size(ssize)
{
    offset_x = screen_size.x/10;
    offset_y = screen_size.y/10;
    back.setSize(sf::Vector2f(float(screen_size.x - 2*offset_x), float(screen_size.y - 2*offset_y)));
    back.setPosition(float(offset_x),float(offset_y));
    background.loadFromFile("../snake_back.png"); //source: Canva.com
    back.setTexture(&background);
    back_end.setSize(sf::Vector2f(float(screen_size.x), float(screen_size.y)));
    background_end.loadFromFile("../snake_back_end.png"); //source: Canva.com
    back_end.setTexture(&background_end);
    head.loadFromFile("../snake_head.png"); //source: Canva.com
    body.loadFromFile("../snake_body.png"); //source: Canva.com
    body2.loadFromFile("../snake_body2.png"); //source: Canva.com
    apple.loadFromFile("../apple.png"); //source: Canva.com
    font.loadFromFile("../FontsFree-Net-IntroRustG-Base2Line.ttf"); //source: https://fontsfree.net/intro-rust-g-base-2-line-font-download.html
    text.setFont(font);
    text.setCharacterSize(model.getSize()/2);
    text.setFillColor(sf::Color::Black);
}

void SnakeView::draw(sf::RenderWindow& window)
{
    window.draw(back);
    sf::CircleShape circle(float(model.getSize()) / 2);
    std::vector<sf::Vector2i> pos = model.getPosition();
    for (int i = 0; i < model.getLength(); ++i) {
        if (i == model.getLength() - 1)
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

void SnakeView::drawEnd(sf::RenderWindow &window, std::vector<sf::Vector2f> &scores, sf::Time &time) {
    window.draw(back_end);
    auto ssize = float(screen_size.x);
    auto msize = float(model.getSize());
    text.setString("Eaten apples: " + std::to_string(int(model.getFoodEaten())));
    text.setPosition((ssize - text.getLocalBounds().width) / 3 + msize/2, float(msize*3.5));
    window.draw(text);
    text.setString("Time: " + std::to_string(time.asSeconds()) + " seconds");
    text.setPosition((ssize - text.getLocalBounds().width) * 2 / 3, float(msize*3.5));
    window.draw(text);
    for(int temp = 0; temp < 10; temp++){
        text.setString(std::to_string(int(scores[temp].x)));
        text.setPosition((ssize - text.getLocalBounds().width) / 3 + msize/2, msize * float(temp + 7));
        window.draw(text);
        text.setString(std::to_string(scores[temp].y));
        text.setPosition((ssize - text.getLocalBounds().width) * 2 / 3, msize * float(temp + 7));
        window.draw(text);
    }
}