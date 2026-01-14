#include "interceptor.h"

#include <SFML/Graphics.hpp>
#include <cstdlib> 
#include <ctime>  
#include <cmath> 

int main() {

    sf::RenderWindow window(sf::VideoMode({800,600}), "Target simulator");
    window.setFramerateLimit(60);

    // Target 
    sf::CircleShape target(15.f);
    target.setFillColor(sf::Color::Red);
    target.setOrigin({15.f, 15.f});
    target.setPosition({400.f, 200.f}); // Start centrally

    sf::Vector2f targetVelocity = {250.f, 250.f};

    Interceptor interceptor;

    sf::Clock clock;
    bool simulationPaused = true;

    while(window.isOpen()) {

        float dt = clock.restart().asSeconds();     // Calculate time each frame

        while(const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto *keyEvent = event->getIf<sf::Event::KeyPressed>()) {
                if (keyEvent->code == sf::Keyboard::Key::Escape) {
                    window.close();
                }
            }

            if (const auto *resizeEvent = event->getIf<sf::Event::Resized>()) {
                sf::Vector2f newSize = sf::Vector2f(resizeEvent->size);

                if(newSize.x > 0 && newSize.y > 0) {
                    sf::View newView(newSize / 2.f, newSize);
                    window.setView(newView);
                }
            }
        }
        
        window.clear(sf::Color::Black);

        window.draw(target);
        window.draw(interceptor.shape);

        window.display();
    }
}