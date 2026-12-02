#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <iostream>
#include <vector>
#include <cmath>  //per funzioni matematiche come tan, sen, cos necessarie alla rotazione della navicella

struct Bullet{
    sf::CircleShape shape;
    sf::Vector2f velocity; //direzione proiettile e rapidità
};

int main(){
    sf::RenderWindow window(
        sf::VideoMode({1280, 720}),
        "Space Defender - Tappa 3"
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
    ship.setOrigin({0.0f, 0.0f}); // per fare la rotazione bene

    std::vector<Bullet> bullets;
    float fireTimer = 0.0f;
    float fireCooldown = 0.15; //intervallo tra 2 colpi
    float shipSpeed = 400.0f; //pixel al secondo

    while(window.isOpen()){
        while(const std::optional event = window.pollEvent()){
            if(event->is<sf::Event::Closed>()){
                window.close();
            }
        }

        float dt = clock.restart().asSeconds(); //calcola quanto dura il fotogramma precedente 
        
        //MOVIMENTO NAVICELLA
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

        //ROTAZIONE NAVICELLA

        //Per avere posizione cursore in coordinate di finestra
        sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
        sf::Vector2f mousePos = window.mapPixelToCoords(mousePixel);

        sf::Vector2f shipPos = ship.getPosition();
        //vettore distanza tra ship e mouse
        float dx = mousePos.x - shipPos.x;
        float dy = mousePos.y - shipPos.y;

        //calcolo dell'angolo in radianti con arctan
        float angle = std::atan2(dy, dx);

        //rotazione ship con aggiunta di 90 gradi per compensare la punta rivolta in alto
        ship.setRotation(sf::radians(angle + 1.570796f));

        //SPARO NAVICELLA
        fireTimer += dt;

        if(sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && fireTimer >= fireCooldown){
            fireTimer = 0.0f;

            Bullet newBullet;
            newBullet.shape.setRadius(3.0f);
            newBullet.shape.setFillColor(sf::Color::Yellow);
            newBullet.shape.setOrigin({3.0f, 3.0f});
            newBullet.shape.setPosition(shipPos);

            float bulletSpeed = 800.0;
            newBullet.velocity = {
                std::cos(angle) * bulletSpeed,
                std::sin(angle) * bulletSpeed

            };

            bullets.push_back(newBullet);
        }

        //aggiornamento posizione proiettili
        for(auto& bullet : bullets){
            bullet.shape.move(bullet.velocity * dt);
        }

        //rimozione proiettili che escono dalla finestra
        std::erase_if(bullets, [](const Bullet& b){
            sf::Vector2f bPos = b.shape.getPosition();
            return (bPos.x < 0.0f || bPos.x > 1280.0f || bPos.y < 0.0f || bPos.y > 720.0f);
        });

        window.clear(sf::Color(15, 15, 30));

        window.draw(ship);

        for(const auto& bullet : bullets){
            window.draw(bullet.shape);
        }
        
        window.display();
    }
    return 0;
}