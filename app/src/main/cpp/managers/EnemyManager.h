#ifndef ENEMY_MANAGER_H
#define ENEMY_MANAGER_H

#include <SFML/Graphics.hpp>
#include <vector>

struct Wrog {
    sf::Vector2f position;
    sf::Vector2f velocity;
    float radius;
};

struct CelWroga {
    sf::Vector2f position;
    float radius;
};

class EnemyManager {
public:
    EnemyManager(const sf::Vector2f& srodek);
    void update(float deltaCzas, float katObrotu, bool trudno);
    void draw(sf::RenderWindow& okno, bool trudno);
    void reset();
    bool checkPlayerCollision(const sf::CircleShape& playerShape);

    std::vector<Wrog>& getWrogowie();
    void removeWrog(size_t index);

private:
    std::vector<Wrog> wrogowie;
    std::vector<CelWroga> cele;
    sf::Vector2f srodek;
    sf::Clock wrogClock;
    sf::Clock celClock;

    void spawnCelWroga();
    void spawnWrog();
};

#endif // ENEMY_MANAGER_H
