#include "BulletManager.h"
#include "Constants.h"
#include "Utils.h"
#include "ResourceManager.h"
#include <cmath>
#include <algorithm>

BulletManager::BulletManager(const sf::Vector2f& srodek) : srodek(srodek) {}

void BulletManager::update(float deltaCzas, float katRad, const sf::Vector2f& playerPos, bool trudno, sf::Sound& shootSound) {
    if (zegarLinii.getElapsedTime().asSeconds() >= 0.2f) {
        std::vector<sf::Vertex> nowaLinia = {
            sf::Vertex(playerPos, sf::Color::White),
            sf::Vertex(srodek, sf::Color::White)
        };

        sf::CircleShape noweKolo(PROMIEN_GRACZA / 6.f);
        noweKolo.setFillColor(sf::Color::White);
        noweKolo.setOrigin(noweKolo.getRadius(), noweKolo.getRadius());
        noweKolo.setPosition(playerPos);

        sf::Vector2f kierunek = srodek - playerPos;
        float dlugosc = std::sqrt(kierunek.x * kierunek.x + kierunek.y * kierunek.y);
        if (dlugosc > 0) {
            kierunek /= dlugosc;
        }

        float poczatkowaPredkosc = 200.f;
        linieIKolka.push_back({ nowaLinia, noweKolo, kierunek, poczatkowaPredkosc });

        if (trudno) {
            shootSound.play();
        }

        zegarLinii.restart();
    }

    for (auto& liniaIKolo : linieIKolka) {
        liniaIKolo.predkosc *= 0.98f;
        if (liniaIKolo.predkosc < 10.f) liniaIKolo.predkosc = 10.f;

        if (katRad != 0.f) {
            Utils::obrocLinie(liniaIKolo.linia.data(), srodek, katRad);
            sf::Vector2f pos = liniaIKolo.kolo.getPosition();
            Utils::obrocPunkt(pos, srodek, katRad);
            liniaIKolo.kolo.setPosition(pos);

            sf::Vector2f nowyKierunek = srodek - pos;
            float len = std::sqrt(nowyKierunek.x * nowyKierunek.x + nowyKierunek.y * nowyKierunek.y);
            if (len > 0) liniaIKolo.kierunek = nowyKierunek / len;
        }

        liniaIKolo.kolo.move(liniaIKolo.kierunek * liniaIKolo.predkosc * deltaCzas);

        float mnoznikRozmiaru = 0.96f;
        liniaIKolo.kolo.setScale(liniaIKolo.kolo.getScale().x * mnoznikRozmiaru,
                                 liniaIKolo.kolo.getScale().y * mnoznikRozmiaru);
        if (liniaIKolo.kolo.getScale().x < 0.1f) liniaIKolo.kolo.setScale(0.1f, 0.1f);

        // Druga faza ruchu - zgodna z oryginalnym run_star.cpp, gdzie move bylo wywolywane dwa razy
        liniaIKolo.kolo.move(liniaIKolo.kierunek * liniaIKolo.predkosc * deltaCzas);
    }

    linieIKolka.erase(std::remove_if(linieIKolka.begin(), linieIKolka.end(), [&](const LiniaIKolo& l) {
        sf::Vector2f p = l.kolo.getPosition();
        float d = std::sqrt(std::pow(p.x - srodek.x, 2) + std::pow(p.y - srodek.y, 2));
        return d < 20.f;
    }), linieIKolka.end());
}

void BulletManager::draw(sf::RenderWindow& okno, bool trudno) {
    if (!trudno) return;
    for (const auto& l : linieIKolka) {
        okno.draw(l.kolo);
    }
}

void BulletManager::reset() {
    linieIKolka.clear();
    zegarLinii.restart();
}

void BulletManager::checkCollisions(EnemyManager& enemyManager, bool trudno, sf::Sound& enemyDeathSound, int& liczbaZabitych) {
    auto& wrogowie = enemyManager.getWrogowie();
    for (size_t i = 0; i < wrogowie.size(); ) {
        bool hit = false;
        for (const auto& l : linieIKolka) {
            if (sprawdzKolizjeKulkaZWrogiem(l.kolo, wrogowie[i])) {
                hit = true;
                break;
            }
        }
        if (hit) {
            liczbaZabitych++;
            if (trudno) enemyDeathSound.play();
            enemyManager.removeWrog(i);
        } else {
            ++i;
        }
    }
}

bool BulletManager::sprawdzKolizjeKulkaZWrogiem(const sf::CircleShape& kulka, const Wrog& wrog) {
    sf::Vector2f diff = kulka.getPosition() - wrog.position;
    float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);
    return dist <= (kulka.getRadius() * kulka.getScale().x + wrog.radius);
}
