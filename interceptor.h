#ifndef INTERCEPTOR_H
#define INTERCEPTOR_H

#include <SFML/Graphics.hpp>
#include <cmath>

class Interceptor {
    public: 
    sf::ConvexShape shape;

    Interceptor() {
        // Triangle shape
        shape.setPointCount(3);
        shape.setPoint(0, {30.f, 0.f});         // Nose
        shape.setPoint(1, {0.f, -8.f});         // Left wing
        shape.setPoint(2, {0.f, 8.f});          // Right wing
        shape.setOrigin({5.f, 0.f});            // Center of rotation
        shape.setFillColor(sf::Color::Cyan); 

        shape.setPosition({400.f, 550.f});      // Bottom centre
        shape.setRotation(sf::degrees(-90.f));  // Pointing upwards
    }
};

#endif