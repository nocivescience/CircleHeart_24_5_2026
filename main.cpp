#include <SFML/Graphics.hpp>
#include <iostream>
#include "vector"

constexpr int WINDOW_WIDTH = 800;
constexpr int WINDOW_HEIGHT = 600;
float posX= 300.f;
float posY= 200.f;

int main() {
    bool enMovimiento= true;
    sf::RenderWindow window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "SFML Application");
    window.setFramerateLimit(60);
    sf::CircleShape circulo(40.f);
    circulo.setFillColor(sf::Color::Red);
    circulo.setPosition(sf::Vector2f(posX, posY));
    while (window.isOpen()) {
        while(const std::optional event= window.pollEvent()){
            if(event->is<sf::Event::Closed>()){
                window.close();
            };
            if(const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()){
            // const auto* keyPressed == (*event).getIf...
            //const auto* keyPressed = event.value().getIf<sf::Event::KeyPressed>();
                if(keyPressed->code==sf::Keyboard::Key::Space){
                    enMovimiento= false;
                }
            };
            if (const auto* keyReleased = event->getIf<sf::Event::KeyReleased>()){
                if(keyReleased->code ==sf::Keyboard::Key::Space){
                    enMovimiento= true;
                }
            };
            if(const auto* mousePressed=event->getIf<sf::Event::MouseButtonPressed>()){
                if(mousePressed->button==sf::Mouse::Button::Left){
                    enMovimiento=false;
                }
            };
            if(const auto * mouseReleased=event->getIf<sf::Event::MouseButtonReleased>()){
                if(mouseReleased->button==sf::Mouse::Button::Left){
                    enMovimiento= true;
                }
            }
        };
        circulo.setPosition(sf::Vector2f(posX, posY));
        if (enMovimiento){
            posX+=1;
        }
        window.clear(sf::Color::Black);
        window.draw(circulo);
        window.display();
    }
    return 0;
}