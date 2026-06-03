#include "Game.h"
#include "Constants.h"
#include "ResourceManager.h"
#include "Utils.h"
#include <iomanip>
#include <sstream>
#include <cmath>

Game::Game() : state(GameState::StartMenu), trudno(false), liczbaZabitych(0), currentRecord(0.0f),
               srodek(ROZMIAR_OKNA / 2.f, ROZMIAR_OKNA / 2.f),
               player(nullptr), enemyManager(nullptr), octagonManager(nullptr), bulletManager(nullptr),
               isPlayingStartMusic(true) {
    // 1. Inicjalizacja okna i widoku
    sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
    window.create(desktop, "RUNSTAR");
    window.setFramerateLimit(60);

     sf::View view;
     view.setSize(ROZMIAR_OKNA, ROZMIAR_OKNA);
     view.setCenter(srodek);
     screenWidth = static_cast<float>(desktop.width);
     screenHeight = static_cast<float>(desktop.height);
     float viewportWidth = screenHeight / screenWidth;
     float viewportLeft = (1.0f - viewportWidth) / 2.0f;
     view.setViewport(sf::FloatRect(viewportLeft, 0.0f, viewportWidth, 1.0f));
     window.setView(view);

    // 2. Ładowanie zasobów
    ResourceManager::getInstance().loadAll();

    // 3. Inicjalizacja obiektów gry
    player = std::make_unique<Player>(srodek);
    enemyManager = std::make_unique<EnemyManager>(srodek);
    octagonManager = std::make_unique<OctagonManager>(srodek);
    bulletManager = std::make_unique<BulletManager>(srodek);

    // 4. Konfiguracja Audio
    startMusic.openFromFile("music/startbackground_music.mp3");
    startMusic.setLoop(true);
    // backgroundMusic.openFromFile("music/background_music.mp3");
    // backgroundMusic.setLoop(true);
    endMusic.openFromFile("music/endbackground_music.mp3");
    endMusic.setLoop(true);

    shootSound.setBuffer(ResourceManager::getInstance().getSoundBuffer("shoot"));
    shootSound.setVolume(40);
    enemyDeathSound.setBuffer(ResourceManager::getInstance().getSoundBuffer("enemy_death"));
    playerDeathSound.setBuffer(ResourceManager::getInstance().getSoundBuffer("ded"));

    // 5. Konfiguracja Osi
    osX[0] = sf::Vertex(sf::Vector2f(-ROZMIAR_OKNA, srodek.y), KOLOR_LINII_PROMIENISTYCH);
    osX[1] = sf::Vertex(sf::Vector2f(ROZMIAR_OKNA * 2, srodek.y), KOLOR_LINII_PROMIENISTYCH);
    osY[0] = sf::Vertex(sf::Vector2f(srodek.x, -ROZMIAR_OKNA), KOLOR_LINII_PROMIENISTYCH);
    osY[1] = sf::Vertex(sf::Vector2f(srodek.x, ROZMIAR_OKNA * 2), KOLOR_LINII_PROMIENISTYCH);
    przekatna1[0] = sf::Vertex(sf::Vector2f(-ROZMIAR_OKNA, -ROZMIAR_OKNA), KOLOR_LINII_PROMIENISTYCH);
    przekatna1[1] = sf::Vertex(sf::Vector2f(ROZMIAR_OKNA * 2, ROZMIAR_OKNA * 2), KOLOR_LINII_PROMIENISTYCH);
    przekatna2[0] = sf::Vertex(sf::Vector2f(-ROZMIAR_OKNA, ROZMIAR_OKNA * 2), KOLOR_LINII_PROMIENISTYCH);
    przekatna2[1] = sf::Vertex(sf::Vector2f(ROZMIAR_OKNA * 2, -ROZMIAR_OKNA), KOLOR_LINII_PROMIENISTYCH);

     backgroundSprite.setTexture(ResourceManager::getInstance().getTexture("background960"));
     backgroundSprite.setScale(static_cast<float>(ROZMIAR_OKNA) / backgroundSprite.getTexture()->getSize().x,
                               static_cast<float>(ROZMIAR_OKNA) / backgroundSprite.getTexture()->getSize().y);

     // Inicjalizacja sprite'ów na paskami
     float viewportWidthCalc = screenHeight / screenWidth;
     float sidebarWidth = (screenWidth - (screenWidth * viewportWidthCalc)) / 2.0f;

      sidebarLeftSprite.setTexture(ResourceManager::getInstance().getTexture("sidebar_left"));
     sidebarLeftSprite.setPosition(0, 0);
     sidebarLeftSprite.setScale(sidebarWidth / sidebarLeftSprite.getTexture()->getSize().x,
                                screenHeight / sidebarLeftSprite.getTexture()->getSize().y);

      // If user provided a right sidebar image, use it; otherwise fall back to STATEK_FRONT
      if (ResourceManager::getInstance().hasTexture("sidebar_right")) {
          sidebarRightSprite.setTexture(ResourceManager::getInstance().getTexture("sidebar_right"));
      } else {
          sidebarRightSprite.setTexture(ResourceManager::getInstance().getTexture("STATEK_FRONT"));
      }
      sidebarRightSprite.setPosition(screenWidth - sidebarWidth, 0);
      sidebarRightSprite.setScale(sidebarWidth / sidebarRightSprite.getTexture()->getSize().x,
                                  screenHeight / sidebarRightSprite.getTexture()->getSize().y);

    // 6. Inicjalizacja Stanu i UI
    state = GameState::StartMenu;
    trudno = false;
    liczbaZabitych = 0;
    currentRecord = Utils::odczytajRekord();
    initUI();
    startMusic.play();
}

void Game::run() {
    sf::Clock clock;
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) window.close();

        if (event.type == sf::Event::LostFocus) handleFocusLost();
        if (event.type == sf::Event::GainedFocus) handleFocusGained();

        if (event.type == sf::Event::TouchBegan) {
            sf::Vector2f worldPos = window.mapPixelToCoords(sf::Vector2i(event.touch.x, event.touch.y));
            if (state == GameState::StartMenu) {
                if (tekstStart.getGlobalBounds().contains(worldPos)) {
                    state = GameState::DifficultySelect;
                }
                if (tekstExit.getGlobalBounds().contains(worldPos)) {
                    window.close();
                    std::exit(0);
                }
            } else if (state == GameState::DifficultySelect) {
                if (tekstEasy.getGlobalBounds().contains(worldPos)) {
                    trudno = false;
                    resetGame();
                    state = GameState::Playing;
                }
                if (tekstHard.getGlobalBounds().contains(worldPos)) {
                    trudno = true;
                    resetGame();
                    state = GameState::Playing;
                }
             } else if (state == GameState::GameOver) {
                 if (tekstMenu.getGlobalBounds().contains(worldPos)) {
                     state = GameState::StartMenu;
                     // Muzyka nie resetuje się - gra dalej
                 }
                 if (tekstRestart.getGlobalBounds().contains(worldPos)) {
                     resetGame();
                     state = GameState::Playing;
                 }
            }
        }
    }
}

void Game::update(float deltaCzas) {
    if (state != GameState::Playing) return;

     if (player->isExploding()) {
         player->updateExplosion(deltaCzas);
         if (player->explosionFinished()) {
             state = GameState::GameOver;

             // Przełączaj między startMusic i endMusic przy każdej śmierci
             if (isPlayingStartMusic) {
                 startMusic.stop();
                 endMusic.play();
                 isPlayingStartMusic = false;
             } else {
                 endMusic.stop();
                 startMusic.play();
                 isPlayingStartMusic = true;
             }

             // Konfiguracja tekstow na koniec
             sf::Time finalTime = gameClock.getElapsedTime();
             std::stringstream ss;
             ss << "Czas: " << std::fixed << std::setprecision(2) << finalTime.asSeconds() << " s";
             tekstCzas.setString(ss.str());
             tekstCzas.setPosition(ROZMIAR_OKNA / 2.f - tekstCzas.getLocalBounds().width / 2.f,
                                   ROZMIAR_OKNA / 3.0f - tekstCzas.getLocalBounds().height / 2.f);

             std::stringstream rekordStream;
             rekordStream << "Rekord: " << std::fixed << std::setprecision(2) << currentRecord << " s";
             tekstRekord.setString(rekordStream.str());
             tekstRekord.setPosition(ROZMIAR_OKNA / 2.f - tekstRekord.getLocalBounds().width / 2.f,
                                     ROZMIAR_OKNA / 2.5f - tekstRekord.getLocalBounds().height / 2.f);

             std::stringstream zabiciStream;
             zabiciStream << "Zabici wrogowie: " << liczbaZabitych;
             tekstZabiciNaKoniec.setString(zabiciStream.str());
             tekstZabiciNaKoniec.setPosition(ROZMIAR_OKNA / 2.f - tekstZabiciNaKoniec.getLocalBounds().width / 2.f,
                                             ROZMIAR_OKNA / 1.8f - tekstZabiciNaKoniec.getLocalBounds().height / 2.f);
         }
         return;
     }

    bool left = false, right = false;
    for (int i = 0; i < 5; ++i) {
        if (sf::Touch::isDown(i)) {
            sf::Vector2f pos = window.mapPixelToCoords(sf::Touch::getPosition(i, window));
            if (pos.x < ROZMIAR_OKNA / 2.f) left = true;
            else right = true;
        }
    }

    float katObrotu = 0.f;
    if (left && !right) katObrotu = -PREDKOSC_OBROTU * deltaCzas;
    else if (right && !left) katObrotu = PREDKOSC_OBROTU * deltaCzas;

    player->update(deltaCzas, left, right);
    float katRad = katObrotu * (3.14159265f / 180.f);

    if (katObrotu != 0.f) {
        Utils::obrocLinie(osX, srodek, katRad);
        Utils::obrocLinie(osY, srodek, katRad);
        Utils::obrocLinie(przekatna1, srodek, katRad);
        Utils::obrocLinie(przekatna2, srodek, katRad);
    }

    octagonManager->update(deltaCzas, katRad);
    enemyManager->update(deltaCzas, katObrotu, trudno);
    bulletManager->update(deltaCzas, katRad, player->getShape().getPosition(), trudno, shootSound);
    bulletManager->checkCollisions(*enemyManager, trudno, enemyDeathSound, liczbaZabitych);

    // HUD Update
    sf::Time time = gameClock.getElapsedTime();
    std::stringstream hudSS;
    hudSS << "Czas: " << std::fixed << std::setprecision(2) << time.asSeconds() << " s";
    tekstTimer.setString(hudSS.str());

    std::stringstream killSS;
    killSS << "Punkty: " << liczbaZabitych;
    tekstZabitych.setString(killSS.str());

    bool collisionDetected = false;
    if (octagonManager->checkCollision(player->getShape())) {
        collisionDetected = true;
    }
    else if (trudno && enemyManager->checkPlayerCollision(player->getShape())) {
        collisionDetected = true;
    }

    if (collisionDetected) {
        player->startExplosion();
        playerDeathSound.play();

        float finalTime = gameClock.getElapsedTime().asSeconds();
        if (finalTime > currentRecord) {
            currentRecord = finalTime;
            Utils::zapiszRekord(currentRecord);
        }
    }
}

void Game::render() {
    window.clear();

    if (state == GameState::Playing) {
        window.draw(backgroundSprite);
        window.draw(osX, 2, sf::Lines);
        window.draw(osY, 2, sf::Lines);
        window.draw(przekatna1, 2, sf::Lines);
        window.draw(przekatna2, 2, sf::Lines);

        octagonManager->draw(window);
        enemyManager->draw(window, trudno);
        bulletManager->draw(window, trudno);
        if (player->isExploding()) player->drawExplosion(window);
        else player->draw(window);

        window.draw(prostokatTimer);
        window.draw(tekstTimer);
        if (trudno) {
            window.draw(ramkaLicznika);
            window.draw(tekstZabitych);
        }
    } else {
        // Menu, DifficultySelect, GameOver - czarne tlo
        window.clear(sf::Color::Black);

        if (state == GameState::StartMenu) {
            drawMenu();
        } else if (state == GameState::DifficultySelect) {
            drawDifficultySelect();
        } else if (state == GameState::GameOver) {
            drawGameOver();
         }
     }

     // Rysowanie sprite'ów na paskami - przełączenie na pixel view
     sf::View pixelView(sf::FloatRect(0, 0, screenWidth, screenHeight));
     sf::View gameView = window.getView();
     window.setView(pixelView);
     window.draw(sidebarLeftSprite);
     window.draw(sidebarRightSprite);
     window.setView(gameView);

     window.display();
 }

void Game::resetGame() {
    player = std::make_unique<Player>(srodek);
    enemyManager->reset();
    octagonManager->reset();
    bulletManager->reset();
    liczbaZabitych = 0;
    gameClock.restart();
    // startMusic.stop(); - Nie zatrzymujemy, ma grac dalej przez rozgrywke
    // backgroundMusic.play(); - wyłączone
}

void Game::handleFocusLost() {
    startMusic.pause();
    // backgroundMusic.pause(); - wyłączone
    endMusic.pause();
}

void Game::handleFocusGained() {
    // Wznowienie muzyki tylko jesli byla zapauzowana przez LostFocus
    if (endMusic.getStatus() == sf::Music::Paused) {
        endMusic.play();
    } else if (startMusic.getStatus() == sf::Music::Paused) {
        startMusic.play();
    }
}

void Game::initUI() {
    sf::Font& font = ResourceManager::getInstance().getFont();

    tekstStart.setFont(font);
    tekstStart.setString("START");
    tekstStart.setCharacterSize(50);
    tekstStart.setFillColor(sf::Color::White);
    tekstStart.setStyle(sf::Text::Bold);
    tekstStart.setPosition(ROZMIAR_OKNA / 2.f - tekstStart.getLocalBounds().width / 2.f,
                           ROZMIAR_OKNA / 2.f - tekstStart.getLocalBounds().height / 5.f);

    tekstRunStar.setFont(font);
    tekstRunStar.setString("RUN-STAR");
    tekstRunStar.setCharacterSize(80);
    tekstRunStar.setFillColor(sf::Color(255, 20, 0));
    tekstRunStar.setStyle(sf::Text::Bold);
    tekstRunStar.setPosition(ROZMIAR_OKNA / 2.f - tekstRunStar.getLocalBounds().width / 2.f,
                             ROZMIAR_OKNA / 3.f - tekstRunStar.getLocalBounds().height / 0.7f);

    tekstExit.setFont(font);
    tekstExit.setString("EXIT");
    tekstExit.setCharacterSize(50);
    tekstExit.setFillColor(sf::Color::White);
    tekstExit.setStyle(sf::Text::Bold);
    tekstExit.setPosition(ROZMIAR_OKNA / 2.f - tekstExit.getLocalBounds().width / 2.f,
                          ROZMIAR_OKNA / 1.5f - tekstExit.getLocalBounds().height / 2.f);

    tekstCredit.setFont(font);
    tekstCredit.setString("M. Eryk, P. Krzysztof, \nP. Michal, S. Maciej");
    tekstCredit.setCharacterSize(20);
    tekstCredit.setFillColor(sf::Color(161, 52, 235));
    tekstCredit.setStyle(sf::Text::Bold);
    tekstCredit.setPosition(ROZMIAR_OKNA / 2.f - tekstExit.getLocalBounds().width / 0.7f,
                            ROZMIAR_OKNA / 1.f - tekstCredit.getLocalBounds().height / 0.7f);

    tekstEasy.setFont(font);
    tekstEasy.setString("EASY");
    tekstEasy.setCharacterSize(50);
    tekstEasy.setFillColor(sf::Color::Green);
    tekstEasy.setStyle(sf::Text::Bold);
    tekstEasy.setPosition(ROZMIAR_OKNA / 2.f - tekstEasy.getLocalBounds().width / 2.f,
                          ROZMIAR_OKNA / 3.0f - tekstEasy.getLocalBounds().height / 2.f);

    tekstHard.setFont(font);
    tekstHard.setString("HARD");
    tekstHard.setCharacterSize(50);
    tekstHard.setFillColor(sf::Color::Red);
    tekstHard.setStyle(sf::Text::Bold);
    tekstHard.setPosition(ROZMIAR_OKNA / 2.f - tekstHard.getLocalBounds().width / 2.f,
                          ROZMIAR_OKNA / 1.5f - tekstHard.getLocalBounds().height / 2.f);

    tekstGameOver.setFont(font);
    tekstGameOver.setString("GAME OVER");
    tekstGameOver.setCharacterSize(50);
    tekstGameOver.setFillColor(sf::Color::Red);
    tekstGameOver.setStyle(sf::Text::Bold);
    tekstGameOver.setPosition(ROZMIAR_OKNA / 2.f - tekstGameOver.getLocalBounds().width / 2.f,
                              ROZMIAR_OKNA / 4.0f - tekstGameOver.getLocalBounds().height / 2.f);

    tekstCzas.setFont(font);
    tekstCzas.setCharacterSize(30);
    tekstCzas.setFillColor(sf::Color::White);

    tekstRekord.setFont(font);
    tekstRekord.setCharacterSize(25);
    tekstRekord.setFillColor(sf::Color(117, 17, 137));

    tekstMenu.setFont(font);
    tekstMenu.setString("Menu");
    tekstMenu.setCharacterSize(50);
    tekstMenu.setFillColor(sf::Color(117, 17, 137));
    tekstMenu.setStyle(sf::Text::Bold);
    tekstMenu.setPosition(ROZMIAR_OKNA / 2.f - tekstMenu.getLocalBounds().width / 2.f,
                          ROZMIAR_OKNA / 1.5f - tekstMenu.getLocalBounds().height / 2.f);

    tekstRestart.setFont(font);
    tekstRestart.setString("Restart");
    tekstRestart.setCharacterSize(50);
    tekstRestart.setFillColor(sf::Color(117, 17, 137));
    tekstRestart.setStyle(sf::Text::Bold);
    tekstRestart.setPosition(ROZMIAR_OKNA / 2.f - tekstRestart.getLocalBounds().width / 2.f,
                             ROZMIAR_OKNA / 1.3f - tekstRestart.getLocalBounds().height / 2.f);

    tekstZabiciNaKoniec.setFont(font);
    tekstZabiciNaKoniec.setCharacterSize(25);
    tekstZabiciNaKoniec.setFillColor(sf::Color::White);

    tekstTimer.setFont(font);
    tekstTimer.setCharacterSize(20);
    tekstTimer.setFillColor(sf::Color::White);
    tekstTimer.setPosition(20.f, 15.f);

    prostokatTimer.setSize(sf::Vector2f(300.f, 30.f));
    prostokatTimer.setFillColor(sf::Color(0, 0, 0, 150));
    prostokatTimer.setOutlineColor(sf::Color(117, 17, 137));
    prostokatTimer.setOutlineThickness(2.f);
    prostokatTimer.setPosition(10.f, 10.f);

    tekstZabitych.setFont(font);
    tekstZabitych.setCharacterSize(20);
    tekstZabitych.setFillColor(sf::Color::White);
    tekstZabitych.setPosition(ROZMIAR_OKNA - 250.f, 15.f);

    ramkaLicznika.setSize(sf::Vector2f(250.f, 30.f));
    ramkaLicznika.setFillColor(sf::Color(0, 0, 0, 150));
    ramkaLicznika.setOutlineColor(sf::Color(117, 17, 137));
    ramkaLicznika.setOutlineThickness(2.f);
    ramkaLicznika.setPosition(ROZMIAR_OKNA - 260.f, 10.f);
}

void Game::drawMenu() {
    window.draw(tekstExit);
    window.draw(tekstStart);
    window.draw(tekstRunStar);
    window.draw(tekstCredit);
}

void Game::drawDifficultySelect() {
    window.draw(tekstEasy);
    window.draw(tekstHard);
}

void Game::drawGameOver() {
    window.draw(tekstMenu);
    window.draw(tekstRestart);
    window.draw(tekstGameOver);
    window.draw(tekstCzas);
    window.draw(tekstRekord);
    if (trudno) window.draw(tekstZabiciNaKoniec);
}
