#include "EnemyManager.h"
#include "ResourceManager.h"
#include "Utils.h"
#include "Constants.h"
#include <cmath>
#include <cstdlib>

EnemyManager::EnemyManager(const sf::Vector2f& srodek) : srodek(srodek) {}

void EnemyManager::update(float deltaCzas, float katObrotu, bool trudno) {
    if (!trudno) return;

    if (celClock.getElapsedTime().asSeconds() >= 2.f) {
        spawnCelWroga();
        celClock.restart();
    }

    if (wrogClock.getElapsedTime().asSeconds() >= 1.f) {
        if (!cele.empty()) {
            spawnWrog();
        }
        wrogClock.restart();
    }

    // Aktualizacja celow
    for (auto it = cele.begin(); it != cele.end();) {
        it->radius *= 1.03f;
        if (it->radius > 50.f) {
            it = cele.erase(it);
        } else {
            ++it;
        }
    }

    // Aktualizacja wrogow
    float katRad = katObrotu * (3.14159265f / 180.f);
    for (auto it = wrogowie.begin(); it != wrogowie.end();) {
        if (katObrotu != 0.f) {
            float newX = it->velocity.x * std::cos(katRad) - it->velocity.y * std::sin(katRad);
            float newY = it->velocity.x * std::sin(katRad) + it->velocity.y * std::cos(katRad);
            it->velocity = sf::Vector2f(newX, newY);
        }

        it->position += it->velocity * deltaCzas;
        it->velocity *= 1.04f;
        it->radius *= 1.03f;

        if (it->radius > 50.f) {
            it = wrogowie.erase(it);
        } else {
            ++it;
        }
    }
}

void EnemyManager::draw(sf::RenderWindow& okno, bool trudno) {
    if (!trudno) return;
    sf::Texture& tex = ResourceManager::getInstance().getTexture("wrog");
    for (const auto& wrog : wrogowie) {
        sf::CircleShape shape(wrog.radius);
        shape.setOrigin(wrog.radius, wrog.radius);
        shape.setPosition(wrog.position);
        shape.setTexture(&tex);
        okno.draw(shape);
    }
}

void EnemyManager::reset() {
    wrogowie.clear();
    cele.clear();
    wrogClock.restart();
    celClock.restart();
}

bool EnemyManager::checkPlayerCollision(const sf::CircleShape& playerShape) {
    sf::Vector2f playerPos = playerShape.getPosition();
    float playerRadius = playerShape.getRadius();

    for (const auto& wrog : wrogowie) {
        sf::Vector2f diff = playerPos - wrog.position;
        float distSq = diff.x * diff.x + diff.y * diff.y;
        float sumRadius = playerRadius + wrog.radius;
        if (distSq <= sumRadius * sumRadius) {
            return true;
        }
    }
    return false;
}

std::vector<Wrog>& EnemyManager::getWrogowie() {
    return wrogowie;
}

void EnemyManager::removeWrog(size_t index) {
    if (index < wrogowie.size()) {
        wrogowie.erase(wrogowie.begin() + index);
    }
}

void EnemyManager::spawnCelWroga() {
    CelWroga cel;
    float kat = static_cast<float>(rand()) / RAND_MAX * 2.f * 3.14f;
    float x = srodek.x + 700.f * std::cos(kat);
    float y = srodek.y + 700.f * std::sin(kat);
    cel.position = sf::Vector2f(x, y);
    cel.radius = 1.f;
    cele.push_back(cel);
}

void EnemyManager::spawnWrog() {
    int idx = rand() % cele.size();
    Wrog wrog;
    wrog.position = srodek;
    sf::Vector2f direction = cele[idx].position - srodek;
    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    if (length != 0.f) {
        wrog.velocity = direction / length * 10.f;
    } else {
        wrog.velocity = sf::Vector2f(0.f, 0.f);
    }
    wrog.radius = 1.f;
    wrogowie.push_back(wrog);
}
