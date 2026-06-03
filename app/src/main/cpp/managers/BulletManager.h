#ifndef BULLET_MANAGER_H
#define BULLET_MANAGER_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include "EnemyManager.h"

struct LiniaIKolo {
    std::vector<sf::Vertex> linia;
    sf::CircleShape kolo;
    sf::Vector2f kierunek;
    float predkosc;
};

class BulletManager {
public:
    BulletManager(const sf::Vector2f& srodek);
    void update(float deltaCzas, float katRad, const sf::Vector2f& playerPos, bool trudno, sf::Sound& shootSound);
    void draw(sf::RenderWindow& okno, bool trudno);
    void reset();

    void checkCollisions(EnemyManager& enemyManager, bool trudno, sf::Sound& enemyDeathSound, int& liczbaZabitych);

private:
    std::vector<LiniaIKolo> linieIKolka;
    sf::Vector2f srodek;
    sf::Clock zegarLinii;

    bool sprawdzKolizjeKulkaZWrogiem(const sf::CircleShape& kulka, const Wrog& wrog);
};

#endif // BULLET_MANAGER_H
