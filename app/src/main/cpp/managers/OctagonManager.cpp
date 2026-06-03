#include "OctagonManager.h"
#include "Constants.h"
#include "Utils.h"
#include <cmath>
#include <algorithm>

OctagonManager::OctagonManager(const sf::Vector2f& srodek)
    : srodek(srodek), przesuniecieObrotu(0.f), aktualnyMnoznikRozrostu(POCZATKOWY_MNOZNIK_ROZROSTU) {
    reset();
}

void OctagonManager::update(float deltaCzas, float katRad) {
    przesuniecieObrotu += katRad;
    aktualnyMnoznikRozrostu += ZWIEKSZENIE_PREDKOSCI * deltaCzas;

    for (size_t i = 0; i < oktagony.size(); ++i) {
        oktagony[i].second *= std::pow(aktualnyMnoznikRozrostu, deltaCzas);
        oktagony[i].first = utworzOktagon(oktagony[i].second);
    }

    for (size_t i = 0; i < czerwoneOktagony.size(); ++i) {
        czerwoneOktagony[i].second *= std::pow(aktualnyMnoznikRozrostu, deltaCzas);
        czerwoneOktagony[i].first = utworzOktagon(czerwoneOktagony[i].second);
    }

    if (oktagony.back().second > 12.f) {
        oktagony.emplace_back(utworzOktagon(POCZATKOWY_PROMIEN), POCZATKOWY_PROMIEN);
        czerwoneOktagony.emplace_back(utworzOktagon(POCZATKOWY_PROMIEN), POCZATKOWY_PROMIEN);
        dziuryWDanychOktagonach.push_back(generujDziury());
    }

    if (oktagony.size() > 50) {
        oktagony.erase(oktagony.begin());
        czerwoneOktagony.erase(czerwoneOktagony.begin());
        dziuryWDanychOktagonach.erase(dziuryWDanychOktagonach.begin());
    }
}

void OctagonManager::draw(sf::RenderWindow& okno) {
    for (const auto& oktagon : oktagony) {
        rysujPelnyOktagon(okno, oktagon.first, KOLOR_OKTAGONOW_BIALY);
    }
    for (size_t i = 0; i < czerwoneOktagony.size(); ++i) {
        rysujOktagonZDziurami(okno, czerwoneOktagony[i].first, dziuryWDanychOktagonach[i], KOLOR_OKTAGONOW_CZERWONY);
    }
}

void OctagonManager::reset() {
    oktagony.clear();
    czerwoneOktagony.clear();
    dziuryWDanychOktagonach.clear();
    przesuniecieObrotu = 0.f;
    aktualnyMnoznikRozrostu = POCZATKOWY_MNOZNIK_ROZROSTU;

    oktagony.emplace_back(utworzOktagon(POCZATKOWY_PROMIEN), POCZATKOWY_PROMIEN);
    czerwoneOktagony.emplace_back(utworzOktagon(POCZATKOWY_PROMIEN), POCZATKOWY_PROMIEN);
    dziuryWDanychOktagonach.push_back(generujDziury());
}

bool OctagonManager::checkCollision(const sf::CircleShape& gracz) {
    for (size_t i = 0; i < czerwoneOktagony.size(); ++i) {
        if (sprawdzKolizjeZLinia(gracz, czerwoneOktagony[i].first, dziuryWDanychOktagonach[i])) {
            return true;
        }
    }
    return false;
}

std::vector<sf::Vector2f> OctagonManager::utworzOktagon(float promien) {
    std::vector<sf::Vector2f> wierzcholki;
    for (int i = 0; i < LICZBA_BOKOW; ++i) {
        float kat = 2 * 3.14159265f * i / LICZBA_BOKOW + przesuniecieObrotu;
        wierzcholki.emplace_back(srodek.x + promien * std::cos(kat),
                                srodek.y + promien * std::sin(kat));
    }
    return wierzcholki;
}

std::vector<int> OctagonManager::generujDziury() {
    std::vector<int> dziury;
    while (dziury.size() < 2) {
        dziury.clear();
        for (int i = 0; i < LICZBA_BOKOW; ++i) {
            if (std::rand() % 2 == 0) {
                dziury.push_back(i);
            }
        }
    }
    return dziury;
}

void OctagonManager::rysujPelnyOktagon(sf::RenderWindow& okno, const std::vector<sf::Vector2f>& wierzcholki, sf::Color kolor) {
    for (size_t i = 0; i < wierzcholki.size(); ++i) {
        sf::Vertex linia[] = {
            sf::Vertex(wierzcholki[i], kolor),
            sf::Vertex(wierzcholki[(i + 1) % wierzcholki.size()], kolor)
        };
        okno.draw(linia, 2, sf::Lines);
    }
}

void OctagonManager::rysujOktagonZDziurami(sf::RenderWindow& okno, const std::vector<sf::Vector2f>& wierzcholki, const std::vector<int>& dziury, sf::Color kolor) {
    for (size_t i = 0; i < wierzcholki.size(); ++i) {
        if (std::find(dziury.begin(), dziury.end(), i) != dziury.end()) {
            continue;
        }
        sf::Vertex linia[] = {
            sf::Vertex(wierzcholki[i], kolor),
            sf::Vertex(wierzcholki[(i + 1) % wierzcholki.size()], kolor)
        };
        okno.draw(linia, 2, sf::Lines);
    }
}

bool OctagonManager::sprawdzKolizjeZLinia(const sf::CircleShape& gracz, const std::vector<sf::Vector2f>& wierzcholki, const std::vector<int>& dziury) {
    sf::Vector2f pozycjaGracza = gracz.getPosition();

    for (size_t i = 0; i < wierzcholki.size(); ++i) {
        if (std::find(dziury.begin(), dziury.end(), i) != dziury.end()) {
            continue;
        }

        sf::Vector2f start = wierzcholki[i];
        sf::Vector2f koniec = wierzcholki[(i + 1) % wierzcholki.size()];

        sf::Vector2f linia = koniec - start;
        sf::Vector2f doGracza = pozycjaGracza - start;

        float dlugoscLinii = std::sqrt(linia.x * linia.x + linia.y * linia.y);
        float t = std::max(0.f, std::min(1.f, (doGracza.x * linia.x + doGracza.y * linia.y) / (dlugoscLinii * dlugoscLinii)));

        sf::Vector2f najblizszyPunkt = start + t * linia;
        float dystans = std::sqrt(std::pow(pozycjaGracza.x - najblizszyPunkt.x, 2) + std::pow(pozycjaGracza.y - najblizszyPunkt.y, 2));

        if (dystans < PROMIEN_GRACZA - TOLERANCJA) {
            return true;
        }
    }
    return false;
}
