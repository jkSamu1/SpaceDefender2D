#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <random>  //per funzioni matematiche come tan, sen, cos necessarie alla rotazione della navicella

const float WORLD_WIDTH = 3000.0f;
const float WORLD_HEIGTH = 3000.0f;
const int NUM_STARS = 400;
const std::string TITOLO = "Space Defender - Tappa 4";

struct Star{
    sf::CircleShape shape;
};

struct Bullet{
    sf::CircleShape shape;
    sf::Vector2f velocity; //direzione proiettile e rapidità
};

int main(){
    sf::RenderWindow window(
        sf::VideoMode({1280, 720}),
        TITOLO
    );
    window.setFramerateLimit(60);

    sf::Clock clock;

    //creazione navicella
    sf::ConvexShape ship;
    ship.setPointCount(3);
    ship.setPoint(0, {0.0f, -20.0f});
    ship.setPoint(1, {-15.0f, 15.0f});
    ship.setPoint(2, {15.0f, 15.0f});
    ship.setFillColor(sf::Color::Cyan);
    ship.setPosition({640,360});
    ship.setOrigin({0.0f, 15.0f}); // per fare la rotazione bene

    std::vector<Bullet> bullets;
    float fireTimer = 0.0f;
    float fireCooldown = 0.15; //intervallo tra 2 colpi
    float shipSpeed = 400.0f; //pixel al secondo

    //creazione vista (dimensione viewport)
    sf::View camera(sf::FloatRect({0.0f, 0.0f}, {1280.0f, 720.0f}));

    //Posiziono navicella al centro della vista
    ship.setPosition({WORLD_WIDTH/2, WORLD_HEIGTH/2});

    //generazione random delle telle
    std::vector<Star> starfield;
    std::mt19937 rng(1337); //seed fisso (sempre stessa mappa)
    std::uniform_real_distribution<float> randX(0.0f, WORLD_WIDTH);
    std::uniform_real_distribution<float> randY(0.0f, WORLD_HEIGTH);
    std::uniform_real_distribution<float> randRad(0.8f, 2.2f);

    for(int i = 0; i<= NUM_STARS; i++){
        Star s;
        float r = randRad(rng);
        s.shape.setRadius(r);
        s.shape.setFillColor(sf::Color(180, 200, 255, 160));
        s.shape.setPosition({randX(rng), randY(rng)});
        starfield.push_back(s);
    }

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
        if(pos.x > (WORLD_WIDTH - 20.0f)) pos.x = WORLD_WIDTH - 20.0f;
        if(pos.y < 20.0f) pos.y = 20.0f;
        if(pos.y > (WORLD_HEIGTH - 20.0f)) pos.y = WORLD_HEIGTH - 20.0f;

        ship.setPosition(pos);

        //vista che segue la navicella
        camera.setCenter(ship.getPosition());
        window.setView(camera);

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
            return (bPos.x < 0.0f || bPos.x > WORLD_WIDTH || bPos.y < 0.0f || bPos.y > WORLD_HEIGTH);
        });

        window.clear(sf::Color(15, 15, 30));

        //DISEGNO DEL MONDO
        window.setView(camera);

        for(const auto& star : starfield){
            window.draw(star.shape);
        }

        for(const auto& bullet : bullets){
            window.draw(bullet.shape);
        }

        window.draw(ship);

        //DISEGNO HUD
        window.setView(window.getDefaultView());

        //vita e punteggio

        window.display();
    }
    return 0;
}