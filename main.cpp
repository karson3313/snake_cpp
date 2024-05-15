#include <SFML/Graphics.hpp>
#include "Model.h"
#include "Controller.h"

void createWindow(sf::RenderWindow& window, sf::Vector2f screen_size){
    Snake s;
    SnakePosition p{};
    Model model(s,p);
    View view(model, screen_size);
    while (window.isOpen())
    {
        sf::Event event{};
        //Controller controller(model, view, event);
        while (window.pollEvent(event))
        {
            //controller.play();
            if (event.type == sf::Event::Closed)
                window.close();
//            else if (event.type == sf::Event::KeyPressed) {
//
//                if (event.key.code == sf::Keyboard::Enter)
//                    createWindow(window, screen_size);
//            }
            }
        window.clear();
        view.draw(window);
        window.display();
        }
    }

int main()
{
    sf::Vector2f screen_size {800, 600};
    sf::RenderWindow window(sf::VideoMode(screen_size.x, screen_size.y), "Grafika w C++/SFML");
    window.setVerticalSyncEnabled(false);
    window.setFramerateLimit(30);
    createWindow(window, screen_size);

    return 0;
}
