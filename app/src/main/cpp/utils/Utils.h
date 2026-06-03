#ifndef UTILS_H
#define UTILS_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

namespace Utils {
    void obrocPunkt(sf::Vector2f& punkt, const sf::Vector2f& srodek, float kat);
    void obrocLinie(sf::Vertex* linia, const sf::Vector2f& srodek, float kat);
    float odczytajRekord();
    void zapiszRekord(float rekord);
}

#endif // UTILS_H
