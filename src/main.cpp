#include <iostream>
#include <string>
#include <cmath>
#include "Vec3.hpp"
#include "Utilities.hpp"
#include "RigidBody.hpp"
#include "World.hpp"
#include <SFML/Graphics.hpp>
#include "Constants.hpp"
using namespace std;


void simulate() {

    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(800, 600)), "Simulation");
    window.setFramerateLimit(60);

    World world;


    world.addBody(RigidBody(Vec3(2.0f, 12.0f, 0.0f), Vec3(0.0f, 0.0f, 0.0f), 1.0f, 1.0f)); // Elastic
    world.addBody(RigidBody(Vec3(6.0f, 12.0f, 0.0f), Vec3(0.0f, 0.0f, 0.0f), 2.0f, 0.5f)); // Semi Elastic
    world.addBody(RigidBody(Vec3(10.0f, 12.0f, 0.0f), Vec3(0.0f, 0.0f, 0.0f), 2.0f, 0.2f)); 
    world.addBody(RigidBody(Vec3(14.0f, 12.0f, 0.0f), Vec3(0.0f, 0.0f, 0.0f), 2.0f, 0.0f)); // Non - Elastic


    while (window.isOpen()) {
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }
        float dt = 1.0f / 60.0f;
        world.update(dt);

        window.clear(sf::Color::Black);

        for (const RigidBody& body : world.bodies) {
            sf::CircleShape circle(20.0f);
            circle.setFillColor(sf::Color::Green);
            circle.setOrigin({20.0f, 20.0f});
        
            float x = body.position.x * PIXELS_PER_METER;
            float y = 600 - (body.position.y * PIXELS_PER_METER);

            circle.setPosition({x, y});
            window.draw(circle);
        
        }
        window.display();
    }

}




int main() {    
    simulate();
}


