#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <string>
#include <SFML/Graphics.hpp>

// Stale gry
const int ROZMIAR_OKNA = 960; // Rozmiar okna gry
const float PROMIEN_GRACZA = 40.f; // Rozmiar gracza
const float PREDKOSC_OBROTU = 150.f; // Predkosc obrotu (stopnie na sekunde)
const float POCZATKOWY_PROMIEN = 1.f; // Poczatkowy promien oktagonow
const float POCZATKOWY_MNOZNIK_ROZROSTU = 2.f; // Poczatkowy mnoznik rozrostu oktagonow
const float ZWIEKSZENIE_PREDKOSCI = 0.1f; // Zwiekszenie mnoznika rozrostu co sekunde
const int LICZBA_BOKOW = 8; // Liczba bokow oktagonu
const float TOLERANCJA = 15.f; // Tolerancja na blad (hitbox)
const float ROZMIAR_WROGA = 20.f; // Rozmiar wroga

// Sciezka do zapisu na Androidzie (wewnetrzna pamiec aplikacji)
const std::string NAZWA_PLIKU = "/data/data/com.example.runstarandroid/files/rekord.txt";

// Kolory
const sf::Color KOLOR_LINII_PROMIENISTYCH = sf::Color(7, 7, 62);
const sf::Color KOLOR_OKTAGONOW_BIALY = sf::Color(207, 221, 255);
const sf::Color KOLOR_OKTAGONOW_CZERWONY = sf::Color::Red;

#endif // CONSTANTS_H
