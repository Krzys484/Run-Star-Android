#ifndef OCTAGON_MANAGER_H
#define OCTAGON_MANAGER_H

#include <SFML/Graphics.hpp>
#include <vector>

class OctagonManager {
public:
    OctagonManager(const sf::Vector2f& srodek);
    void update(float deltaCzas, float katRad);
    void draw(sf::RenderWindow& okno);
    void reset();

    bool checkCollision(const sf::CircleShape& gracz);

private:
    sf::Vector2f srodek;
    float przesuniecieObrotu;
    float aktualnyMnoznikRozrostu;
    std::vector<std::pair<std::vector<sf::Vector2f>, float>> oktagony;
    std::vector<std::pair<std::vector<sf::Vector2f>, float>> czerwoneOktagony;
    std::vector<std::vector<int>> dziuryWDanychOktagonach;

    std::vector<sf::Vector2f> utworzOktagon(float promien);
    std::vector<int> generujDziury();
    void rysujPelnyOktagon(sf::RenderWindow& okno, const std::vector<sf::Vector2f>& wierzcholki, sf::Color kolor);
    void rysujOktagonZDziurami(sf::RenderWindow& okno, const std::vector<sf::Vector2f>& wierzcholki, const std::vector<int>& dziury, sf::Color kolor);
    bool sprawdzKolizjeZLinia(const sf::CircleShape& gracz, const std::vector<sf::Vector2f>& wierzcholki, const std::vector<int>& dziury);
};

#endif // OCTAGON_MANAGER_H
