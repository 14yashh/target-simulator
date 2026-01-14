#ifndef INTERCEPTOR_H
#define INTERCEPTOR_H

#include <SFML/Graphics.hpp>
#include <cmath>

class Interceptor {
    public: 
    sf::ConvexShape shape;
    sf::Vector2f velocity;
    float heading;
    float previousLOSAngle;
    
    float speed = 300.f; 
    float acceleration = 200.f;
    float maxSpeed = 400.f;
    bool isActive = false;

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

    void launch(sf::Vector2f startPos, sf::Vector2f targetPos) {
        shape.setPosition(startPos);
        isActive = true;
        heading = -90.f; // Point up
        speed = 0.f;    
        
        // Calculate initial LOS
        sf::Vector2f diff = targetPos - startPos;
        previousLOSAngle = std::atan2(diff.y, diff.x) * 180.f / 3.14159f;
    }

    void update(float dt, sf::Vector2f targetPos) {
        if (!isActive) return;

        sf::Vector2f diff = targetPos - shape.getPosition();
        
        // Proportional Navigation
        float currentLOSAngle = std::atan2(diff.y, diff.x) * 180.f / 3.14159f;
        float dLambda = currentLOSAngle - previousLOSAngle;

        // Angle Wrap Fix 
        if (dLambda > 180.f) {
            dLambda -= 360.f;
        }
        if (dLambda < -180.f) {
            dLambda += 360.f;
        }
        
        float turnAmount = 4.0f * dLambda;      // Try to keep DLambda 0
        heading += turnAmount;

        speed += acceleration * dt;
        if (speed > maxSpeed) {
            speed = maxSpeed;
        }

        float rad = heading * 3.14159f / 180.f;
        velocity = sf::Vector2f(std::cos(rad) * speed, std::sin(rad) * speed);
        
        shape.move(velocity * dt);
        shape.setRotation(sf::degrees(heading));
        
        previousLOSAngle = currentLOSAngle;
    }
};

#endif