#ifndef INTERCEPTOR_H
#define INTERCEPTOR_H

#include <SFML/Graphics.hpp>
#include <cmath>
#include <vector>
#include <cstdint> 

struct Trail {
    sf::Vector2f position;
};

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

    std::vector<Trail> trailParticles; 
    float trailTimer = 0.f;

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
        
        trailParticles.clear();
        trailTimer = 0.f;
        
        // Calculate initial LOS
        sf::Vector2f diff = targetPos - startPos;
        previousLOSAngle = std::atan2(diff.y, diff.x) * 180.f / 3.14159f;
    }

    void update(float dt, sf::Vector2f targetPos) {
        if (!isActive) return;

        trailTimer += dt;
        
        if (trailTimer > 0.02f) { 
            trailTimer = 0.f;
            trailParticles.push_back({shape.getPosition()}); 
        }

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

    void draw(sf::RenderWindow& window) {
        sf::CircleShape puff(3.f); // Radius of trail puff
        puff.setOrigin({3.f, 3.f});
        
        puff.setFillColor(sf::Color(150, 150, 150, 100)); 

        for (const auto& t : trailParticles) {
            puff.setPosition(t.position);
            window.draw(puff);
        }
        window.draw(shape);
    }
};

#endif