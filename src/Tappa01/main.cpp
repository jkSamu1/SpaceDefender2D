#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <iostream>


int main(){
    sf::RenderWindow window(
        sf::VideoMode({1280, 720}),
        "Space Defender - Tappa 1"
    );
    window.setFramerateLimit(60);

    sf::Clock clock;

    while(window.isOpen()){
        while(const std::optional event = window.pollEvent()){
            if(event->is<sf::Event::Closed>()){
                window.close();
            }
        }

        float dt = clock.restart().asSeconds(); //calcola quanto dura il fotogramma precedente

        window.clear(sf::Color(15, 15, 30));
        
        window.display();
    }
    return 0;
}