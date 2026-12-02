#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <iostream>


int main(){
    sf::RenderWindow window(
        sf::VideoMode({1280, 720}),
        "Space Defender - Tappa 2"
    );
    window.setFramerateLimit(60);

    sf::Clock clock;

    //creazione navicella
    sf::ConvexShape ship;
    ship.setPointCount(3);
    ship.setPoint(0, {0.0f, -20.0f});
    ship.setPoint(1, {-15.0f, 15.0f});
    ship.setPoint(0, {15.0f, 15.0f});
    ship.setFillColor(sf::Color::Cyan);
    ship.setPosition({640,360});

    float shipSpeed = 400.0f; //pixel al secondo

    while(window.isOpen()){
        while(const std::optional event = window.pollEvent()){
            if(event->is<sf::Event::Closed>()){
                window.close();
            }
        }

        float dt = clock.restart().asSeconds(); //calcola quanto dura il fotogramma precedente 
        
        sf::Vector2f movement{0.0f, 0.0f};

        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) movement.y -= 1.0f;
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) movement.x -= 1.0f;
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) movement.y += 1.0f;
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) movement.x += 1.0f;

        /*if(movement.x != 0.0f || movement.y != 0.0f){
            float length = std::sqrt(movement.x*movement.x + movement.y*movement.y);
            movement /= length;
        }*/

        ship.move(movement*shipSpeed*dt);

        sf::Vector2f pos = ship.getPosition();
        if(pos.x < 20.0f) pos.x = 20.0f;
        if(pos.x > 1260.0f) pos.x = 1260.0f;
        if(pos.y < 20.0f) pos.y = 20.0f;
        if(pos.y > 700.0f) pos.y = 700.0f;

        ship.setPosition(pos);

        window.clear(sf::Color(15, 15, 30));

        window.draw(ship);
        
        window.display();
    }
    return 0;
}