#include "Utils.h"
#include "Constants.h"
#include <fstream>
#include <cmath>
#include <algorithm>

namespace Utils {

void obrocPunkt(sf::Vector2f& punkt, const sf::Vector2f& srodek, float kat) {
    sf::Vector2f kierunek = punkt - srodek;
    float obroconyX = kierunek.x * std::cos(kat) - kierunek.y * std::sin(kat);
    float obroconyY = kierunek.x * std::sin(kat) + kierunek.y * std::cos(kat);
    punkt = srodek + sf::Vector2f(obroconyX, obroconyY);
}

void obrocLinie(sf::Vertex* linia, const sf::Vector2f& srodek, float kat) {
    for (int i = 0; i < 2; ++i) {
        obrocPunkt(linia[i].position, srodek, kat);
    }
}

float odczytajRekord() {
    std::ifstream plik(NAZWA_PLIKU);
    if (plik.is_open()) {
        float rekord;
        plik >> rekord;
        plik.close();
        return rekord;
    }
    return 0.0f;
}

void zapiszRekord(float rekord) {
    std::ofstream plik(NAZWA_PLIKU);
    if (plik.is_open()) {
        plik << rekord;
        plik.close();
    }
}

}
