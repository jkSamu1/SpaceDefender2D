#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <vector>
#include <string>
#include <iostream>
#include <cmath>
#include <random>  //per funzioni matematiche come tan, sen, cos necessarie alla rotazione della navicella
#include <algorithm>

const float WORLD_WIDTH = 3000.0f;
const float WORLD_HEIGHT = 3000.0f;
const int NUM_STARS = 400;
const std::string TITOLO = "Space Defender - Tappa 7";

enum class GameState{
    Playing,
    GameOver
};

enum class EnemyType{
    Fast,  //giallo
    Tank, //viola
    Standard  //rosso
};

struct Star{
    sf::CircleShape shape;
};

struct Bullet{
    sf::CircleShape shape;
    sf::Vector2f velocity; //direzione proiettile e rapidità
    bool isDestroyed = false;
};

struct Enemy{
    sf::ConvexShape shape;
    EnemyType type = EnemyType::Standard;
    float speed = 200.0f;
    int maxHealth = 3;
    int health = 3;
    int points = 100; //punti std
    float barWidth = 30.0f; //larghezza barra della vita sopra il nemico
};

int main(){
    sf::RenderWindow window(
        sf::VideoMode({1280, 720}),
        TITOLO
    );
    window.setFramerateLimit(60);

    sf::Clock clock;

    //confini del mondo
    sf::RectangleShape worldBounds({WORLD_WIDTH, WORLD_HEIGHT});
    worldBounds.setPosition({0.0f, 0.0f});
    worldBounds.setFillColor(sf::Color::Transparent);
    worldBounds.setOutlineThickness(-8.0f);
    worldBounds.setOutlineColor(sf::Color(0, 220, 255, 220));

    //prova con linee a griglia
    std::vector<sf::RectangleShape> gridLines;
    float gridSpacing = 200.0f;

    for(float i = 0; i <= WORLD_WIDTH; i += gridSpacing){
        sf::RectangleShape line({2.0f, WORLD_HEIGHT});
        line.setPosition({i, 0.0f});
        line.setFillColor(sf::Color(255, 255, 255, 20));
        gridLines.push_back(line);
    }
    for(float i = 0; i <= WORLD_HEIGHT; i += gridSpacing){
        sf::RectangleShape line({WORLD_WIDTH, 2.0f});
        line.setPosition({0.0f, i});
        line.setFillColor(sf::Color(255, 255, 255, 20));
        gridLines.push_back(line);
    }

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
    ship.setPosition({WORLD_WIDTH/2, WORLD_HEIGHT/2});

    //generazione random delle telle
    std::vector<Star> starfield;
    std::mt19937 rng(1337); //seed fisso (sempre stessa mappa)
    std::uniform_real_distribution<float> randX(0.0f, WORLD_WIDTH);
    std::uniform_real_distribution<float> randY(0.0f, WORLD_HEIGHT);
    std::uniform_real_distribution<float> randRad(0.8f, 2.2f);

    for(int i = 0; i<= NUM_STARS; i++){
        Star s;
        float r = randRad(rng);
        s.shape.setRadius(r);
        s.shape.setFillColor(sf::Color(180, 200, 255, 160));
        s.shape.setPosition({randX(rng), randY(rng)});
        starfield.push_back(s);
    }

    GameState currentState = GameState::Playing;

    int playerHealth = 3;
    int playerMaxHealth = 3;

    //invulnerabilità dopo che si viene colpiti
    float invincibilityTimer = 0.0f;
    const float INVINCIBILITY_DURATION = 1.5f; 

    //generazione nemici
    std::vector<Enemy> enemies;

    //generazione random di coordinate ma lungo i bordi della mappa
    std::uniform_real_distribution<float> randEnemySpawnX(50.0f, WORLD_WIDTH - 50.0f);
    std::uniform_real_distribution<float> randEnemySpawnY(50.0f, WORLD_HEIGHT - 50.0f);
    std::uniform_int_distribution<int> randEdge(0, 3);

    const float BASE_SPAWN_INTERVAL = 1.2f; //di base un nemico ogni 1.2 secondi
    const float MIN_SPAWN_INTERVAL = 0.35f; //limite max di nemici generati
    
    float enemySpawnInterval = BASE_SPAWN_INTERVAL;
    float enemySpawnTimer = 0.0f;

    std::uniform_int_distribution<int> distEnemyType(1, 100); //numero da 1 a 100 che definisce la prob di nascita di ogni classe

    int score = 0;
    int multiplier = 1;
    int killStreak = 0;
    const int MAX_MULTIPLIER = 10;

    sf::Font font;
    if(!font.openFromFile("assets/fonts/arial.ttf")){
        std::cerr<<"Font non trovato";
        return 1;
    }

    sf::Text scoreText(font);
    scoreText.setCharacterSize(24);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition({1280.0f - 250.0f, 20.0f});

    sf::Text multiplierText(font);
    multiplierText.setCharacterSize(20);
    multiplierText.setFillColor(sf::Color::Yellow);
    multiplierText.setPosition({1280.0f - 250.0f, 50.0f});


    while(window.isOpen()){
        while(const std::optional event = window.pollEvent()){
            if(event->is<sf::Event::Closed>()){
                window.close();
            }
        }

        float dt = clock.restart().asSeconds(); //calcola quanto dura il fotogramma precedente 

        //GAME LOOP QUANDO IL GIOCO E' IN CORSO
        if(currentState == GameState::Playing){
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
            if(pos.y > (WORLD_HEIGHT - 20.0f)) pos.y = WORLD_HEIGHT - 20.0f;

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

            //CALCOLO DINAMICO DIFFICOLTA' IN BASE AL PUNTEGGIO
            float difficultyReduction = static_cast<float>(score) * 0.00008f;
            enemySpawnInterval = std::max(MIN_SPAWN_INTERVAL, BASE_SPAWN_INTERVAL - difficultyReduction);

            //GENERAZIONE NEMICI
            enemySpawnTimer += dt;

            if(enemySpawnTimer >= enemySpawnInterval){
                enemySpawnTimer = 0.0f;

                Enemy newEnemy;
                int roll = distEnemyType(rng);
                
                if(roll <= 55){
                    //55% prob std
                    newEnemy.type = EnemyType::Standard;
                    newEnemy.speed = 190.0f;
                    newEnemy.maxHealth = 3;
                    newEnemy.health = 3;
                    newEnemy.points = 100;
                    newEnemy.barWidth = 30.0f;

                    newEnemy.shape.setPointCount(4);
                    newEnemy.shape.setPoint(0, { 0.0f, -15.0f});
                    newEnemy.shape.setPoint(1, { 10.0f,   0.0f});
                    newEnemy.shape.setPoint(2, { 0.0f,  15.0f});
                    newEnemy.shape.setPoint(3, {-10.0f,   0.0f});
                    newEnemy.shape.setFillColor(sf::Color(255, 50, 50));
                }else if(roll <= 85){
                    //30% prob fast
                    newEnemy.type = EnemyType::Fast;
                    newEnemy.speed = 310.0f;
                    newEnemy.maxHealth = 1;
                    newEnemy.health = 1;
                    newEnemy.points = 150;
                    newEnemy.barWidth = 22.0f;

                    newEnemy.shape.setPointCount(3);
                    newEnemy.shape.setPoint(0, {  0.0f, -14.0f});
                    newEnemy.shape.setPoint(1, {  8.0f,  10.0f});
                    newEnemy.shape.setPoint(2, { -8.0f,  10.0f});
                    newEnemy.shape.setFillColor(sf::Color(255, 215, 0));
                }else{
                    //15% prob tank
                    newEnemy.type = EnemyType::Tank;
                    newEnemy.speed = 110.0f;
                    newEnemy.maxHealth = 6;
                    newEnemy.health = 6;
                    newEnemy.points = 300;
                    newEnemy.barWidth = 46.0f;

                    newEnemy.shape.setPointCount(6);
                    newEnemy.shape.setPoint(0, {  0.0f, -22.0f});
                    newEnemy.shape.setPoint(1, { 19.0f, -11.0f});
                    newEnemy.shape.setPoint(2, { 19.0f,  11.0f});
                    newEnemy.shape.setPoint(3, {  0.0f,  22.0f});
                    newEnemy.shape.setPoint(4, {-19.0f,  11.0f});
                    newEnemy.shape.setPoint(5, {-19.0f, -11.0f});
                    newEnemy.shape.setFillColor(sf::Color(180, 50, 255));
                }
                newEnemy.shape.setOrigin({0.0f, 0.0f});

                sf::Vector2f spawnPos;
                int side = randEdge(rng);
                if(side == 0) spawnPos = {randEnemySpawnX(rng), 50.0f};
                else if(side == 1) spawnPos = {WORLD_WIDTH - 50.0f, randEnemySpawnY(rng)};
                else if(side == 2) spawnPos = {randEnemySpawnX(rng), WORLD_HEIGHT - 50.0f};
                else spawnPos = {50.0f, randEnemySpawnY(rng)};

                newEnemy.shape.setPosition(spawnPos);
                enemies.push_back(newEnemy);
            }

            for(auto& enemy : enemies){
                sf::Vector2f enemyPos = enemy.shape.getPosition();
                sf::Vector2f direz = shipPos - enemyPos;

                float distance = std::sqrt(direz.x * direz.x + direz.y * direz.y);

                if(distance > 0.0f){
                    direz /= distance; //normalizzazione del vettore direzione
                }

                enemy.shape.move(direz * enemy.speed * dt);

                float enemyAngle = std::atan2(direz.x, direz.y);
                enemy.shape.setRotation(sf::radians(enemyAngle + 1.570796f));
            }
            
            //aggiornamento posizione proiettili
            for(auto& bullet : bullets){
                bullet.shape.move(bullet.velocity * dt);
            }

            //gestione collisionei proiettili
            for(auto& bullet : bullets){
                sf::FloatRect bulletBounds = bullet.shape.getGlobalBounds();

                for(auto& enemy : enemies){
                    if(enemy.health > 0){
                        sf::FloatRect enemyBounds = enemy.shape.getGlobalBounds();

                        if(bulletBounds.findIntersection(enemyBounds)){
                            enemy.health--;
                            bullet.isDestroyed = true;

                            if(enemy.health <= 0){
                                killStreak++;

                                if((killStreak % 5) == 0 && multiplier < MAX_MULTIPLIER){
                                    multiplier++;
                                }

                                score += enemy.points*multiplier;
                            }
                        }
                    }
                }
            }

            //GESTIONE VITA NAVICELLA
            if(invincibilityTimer > 0.0f){
                invincibilityTimer -= dt;
            }

            sf::FloatRect playerBounds = ship.getGlobalBounds();

            for(auto& enemy : enemies){
                sf::FloatRect enemyBounds = enemy.shape.getGlobalBounds();
                
                if(invincibilityTimer <= 0.0f && playerBounds.findIntersection(enemyBounds)){
                    playerHealth--;
                    invincibilityTimer = INVINCIBILITY_DURATION; //attiva invulnerabilità

                    enemy.health = 0;

                    //azzeramento moltiplicatore e killstreak
                    multiplier = 1;
                    killStreak = 0;

                    if(playerHealth <= 0){
                        playerHealth = 0;
                        currentState = GameState::GameOver;
                    }

                    break; //uscita dal ciclo per evitare collisioni multiple in un unico frame
                }
            }

            //lampeggio personaggio se invulnerabile
            if(invincibilityTimer > 0.0f){
                int blink = static_cast<int>(invincibilityTimer * 10.0f) % 2; //alterna tra 0 e 1 ogni 0.1 secondi

                if(blink == 0) ship.setFillColor(sf::Color(0, 255, 255, 80)); //semi-trasparente
                else ship.setFillColor(sf::Color(0, 255, 255, 255)); //opaco std
            }
            else ship.setFillColor(sf::Color::Cyan); //colore std della navicella
            

            //rimozione nemici se uccisi
            std::erase_if(enemies, [](const Enemy& e){
                return e.health <= 0;
            });
            //rimozione proiettili che escono dalla finestra
            std::erase_if(bullets, [](const Bullet& b){
                sf::Vector2f bPos = b.shape.getPosition();
                bool outOfBounds = (bPos.x < 0.0f || bPos.x > WORLD_WIDTH || bPos.y < 0.0f || bPos.y > WORLD_HEIGHT);
            
                return outOfBounds || b.isDestroyed;
            });
        }
        else if(currentState == GameState::GameOver){
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R)){
                //Ripristino stato di gioco
                playerHealth = playerMaxHealth;
                invincibilityTimer = 0.0f;
                ship.setPosition({WORLD_WIDTH/2.0f, WORLD_HEIGHT/2.0f});

                score = 0;
                multiplier = 1;
                killStreak = 0;

                bullets.clear();
                enemies.clear();

                fireTimer = 0.0f;
                enemySpawnTimer = 0.0f;

                currentState = GameState::Playing;
            }
        }

        window.clear(sf::Color(15, 15, 30));

        //DISEGNO DEL MONDO
        window.setView(camera);

        for(const auto& line : gridLines){
            window.draw(line);
        }
        for(const auto& star : starfield){
            window.draw(star.shape);
        }

        window.draw(worldBounds);

        //DISEGNO PROIETTILI E NEMICI
        for(const auto& bullet : bullets){
            window.draw(bullet.shape);
        }

        for (const auto& enemy : enemies) {
            window.draw(enemy.shape);

            //disegno barra della vita
            sf::Vector2f pos = enemy.shape.getPosition();
            float barWidth = enemy.barWidth;
            float barHeight = 4.0f;
            float offsetY = 25.0f; //distanza sopra il nemico

            //SFONDO BARRA (ROSSO)
            sf::RectangleShape bgBar({barWidth, barHeight});
            bgBar.setFillColor(sf::Color(100, 0, 0));
            bgBar.setOrigin({barWidth/2.0f, barHeight/2.0f});
            bgBar.setPosition({pos.x, (pos.y - offsetY)});

            //BARRA VITA (VERDE)
            float healthPercentage = static_cast<float>(enemy.health) / enemy.maxHealth;
            sf::RectangleShape fgBar({(barWidth * healthPercentage), barHeight});
            fgBar.setFillColor(sf::Color::Green);
            fgBar.setOrigin({barWidth/2.0f, barHeight/2.0f});
            fgBar.setPosition({pos.x, (pos.y - offsetY)});

            window.draw(bgBar);
            window.draw(fgBar);
        }

        window.draw(ship);

        //DISEGNO HUD
        window.setView(window.getDefaultView());

        //vita e punteggio
        float hearthSize = 18.0f;
        float hearthSpacing = 26.0f;

        for(int i = 0; i < playerMaxHealth; ++i){
            sf::RectangleShape hearth({hearthSize, hearthSize});
            hearth.setPosition({20.0f + (i * hearthSpacing), 20.0f});

            if(i < playerHealth) hearth.setFillColor(sf::Color::Green);
            else hearth.setFillColor(sf::Color(60, 60, 60));

            window.draw(hearth);
        }

        //punteggio e moltiplicatore
        scoreText.setString("SCORE: " + std::to_string(score));
        window.draw(scoreText);

        multiplierText.setString("MULTIPLIER: x" + std::to_string(multiplier));
        window.draw(multiplierText);
        
        //overlay del gameover
        if(currentState == GameState::GameOver){
             //sfondo scuro semitrasparente a tutto schermo
            sf::RectangleShape overlay({1280.0f, 720.0f});
            overlay.setFillColor(sf::Color(0, 0, 0, 180));
            window.draw(overlay);

            //messaggio di game over
            sf::RectangleShape msgBox({400.0f, 120.0f});
            msgBox.setOrigin({200.0f, 60.0f});
            msgBox.setPosition({640.0f, 360.0f});
            msgBox.setFillColor(sf::Color(150, 0, 0, 220));
            msgBox.setOutlineThickness(3.0f);
            msgBox.setOutlineColor(sf::Color::White);
            window.draw(msgBox);

            sf::Text finalScoreText(font);
            finalScoreText.setCharacterSize(22);
            finalScoreText.setFillColor(sf::Color::Yellow);
            finalScoreText.setString("GAME OVER\nFINAL SCORE: " + std::to_string(score) + "\nPREMI R PER RESTARTARE");
            finalScoreText.setOrigin({finalScoreText.getLocalBounds().size.x / 2.0f, finalScoreText.getLocalBounds().size.y / 2.0f});
            finalScoreText.setPosition({640.0f, 350.0f});
            window.draw(finalScoreText);
        }

        window.display();
    }
    return 0;
}