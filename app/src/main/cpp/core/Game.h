#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <memory>
#include "Player.h"
#include "EnemyManager.h"
#include "OctagonManager.h"
#include "BulletManager.h"

enum class GameState { StartMenu, DifficultySelect, Playing, GameOver };

class Game {
public:
    Game();
    void run();

private:
    sf::RenderWindow window;
    GameState state;
    bool trudno;
    int liczbaZabitych;
    float currentRecord;
    sf::Vector2f srodek;
    float screenWidth, screenHeight; // Rozmiary ekranu w pikselach

    std::unique_ptr<Player> player;
    std::unique_ptr<EnemyManager> enemyManager;
    std::unique_ptr<OctagonManager> octagonManager;
    std::unique_ptr<BulletManager> bulletManager;

    sf::Music backgroundMusic;
    sf::Music startMusic;
    sf::Music endMusic;
    bool isPlayingStartMusic; // true gdy gra startMusic, false gdy gra endMusic
    sf::Sound shootSound;
    sf::Sound enemyDeathSound;
    sf::Sound playerDeathSound;

    sf::Vertex osX[2], osY[2], przekatna1[2], przekatna2[2];
    sf::Sprite backgroundSprite;
    sf::Sprite sidebarLeftSprite, sidebarRightSprite; // Grafiki na paskami
    sf::Clock gameClock;

    // UI elements
    sf::Text tekstStart, tekstRunStar, tekstExit, tekstCredit;
    sf::Text tekstEasy, tekstHard;
    sf::Text tekstGameOver, tekstCzas, tekstRekord, tekstMenu, tekstRestart, tekstNowyRekord;
    sf::Text tekstTimer, tekstZabitych, tekstZabiciNaKoniec;
    sf::RectangleShape prostokatTimer, ramkaLicznika;

    void processEvents();
    void update(float deltaCzas);
    void render();
    void resetGame();
    void handleFocusLost();
    void handleFocusGained();
    void initUI();

    void drawMenu();
    void drawDifficultySelect();
    void drawGameOver();
};

#endif // GAME_H
