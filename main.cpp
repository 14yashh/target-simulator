#include "interceptor.h"

#include <SFML/Graphics.hpp>
#include <cstdlib> 
#include <ctime>  
#include <cmath> 

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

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

            if (const auto* mousePress = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mousePress->button == sf::Mouse::Button::Right) {
                    simulationPaused = false; 
                    
                    // Randomize direction 
                    float randX = (std::rand() % 2 == 0) ? 250.f : -250.f;
                    float randY = (std::rand() % 2 == 0) ? 150.f : -150.f;
                    targetVelocity = {randX, randY};

                    sf::Vector2u winSize = window.getSize();
                    float launchX = static_cast<float>(winSize.x) / 2.f;
                    float launchY = static_cast<float>(winSize.y) - 50.f;

                    // Launch from new center
                    interceptor.launch({launchX, launchY}, target.getPosition());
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
        if (!simulationPaused) { 
            target.move(targetVelocity * dt);
            
            // Bounce Target
            sf::Vector2f pos = target.getPosition();
            sf::Vector2u size = window.getSize();
            float r = target.getRadius();

            if (pos.x + r > size.x) {
                targetVelocity.x = -std::abs(targetVelocity.x);
            }
            if (pos.x - r < 0) {
                targetVelocity.x = std::abs(targetVelocity.x);
            }
            if (pos.y - r < 0) {
                targetVelocity.y = std::abs(targetVelocity.y);
            }
            if (pos.y + r > size.y) {
                targetVelocity.y = -std::abs(targetVelocity.y);
            }

            // Update Interceptor
            interceptor.update(dt, target.getPosition());

            // Collision Check
            sf::Vector2f diff = target.getPosition() - interceptor.shape.getPosition();
            float distance = std::hypot(diff.x, diff.y);

            if (distance < 20.f) {
                simulationPaused = true; 
                interceptor.isActive = false;
            }
        }
        
        window.clear(sf::Color::Black);

        window.draw(target);
        if (interceptor.isActive || simulationPaused) {
            interceptor.draw(window); 
        }

        window.display();
    }
}