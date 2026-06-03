#include "ResourceManager.h"
#include <iostream>

ResourceManager& ResourceManager::getInstance() {
    static ResourceManager instance;
    return instance;
}

bool ResourceManager::loadAll() {
    bool success = true;

    success &= loadTexture("STATEK_FRONT", "images/STATEK_FRONT.png");
    success &= loadTexture("STATEK_LEFT", "images/STATEK_LEFT.png");
    success &= loadTexture("STATEK_RIGHT", "images/STATEK_RIGHT.png");
    success &= loadTexture("explosion1", "images/explosion1.png");
    success &= loadTexture("explosion2", "images/explosion2.png");
    success &= loadTexture("explosion3", "images/explosion3.png");
    success &= loadTexture("explosion4", "images/explosion4.png");
    success &= loadTexture("explosion5", "images/explosion5.png");
    success &= loadTexture("background960", "images/background960.png");
    success &= loadTexture("background", "images/background.png");
    // Dodatkowa grafika paska bocznego dodana przez uzytkownika (lewy pasek)
    success &= loadTexture("sidebar_left", "images/sidebar_left.png");
    // Opcjonalny prawy pasek - jeśli plik istnieje, zostanie załadowany, ale nie wpływa na sukces całości
    loadTexture("sidebar_right", "images/sidebar_right.png");
    success &= loadTexture("wrog", "images/wrog.png");

    success &= loadSoundBuffer("shoot", "music/shoot.wav");
    success &= loadSoundBuffer("enemy_death", "music/enemy_death.wav");
    success &= loadSoundBuffer("ded", "music/ded.wav");

    if (!font.loadFromFile("press.ttf")) {
        std::cerr << "Nie udalo sie zaladowac czcionki press.ttf" << std::endl;
        success = false;
    }

    return success;
}

bool ResourceManager::hasTexture(const std::string& name) {
    return textures.find(name) != textures.end();
}

bool ResourceManager::loadTexture(const std::string& name, const std::string& path) {
    if (!textures[name].loadFromFile(path)) {
        std::cerr << "Nie udalo sie zaladowac tekstury: " << path << std::endl;
        return false;
    }
    return true;
}

bool ResourceManager::loadSoundBuffer(const std::string& name, const std::string& path) {
    if (!soundBuffers[name].loadFromFile(path)) {
        std::cerr << "Nie udalo sie zaladowac dzwieku: " << path << std::endl;
        return false;
    }
    return true;
}

sf::Texture& ResourceManager::getTexture(const std::string& name) {
    auto it = textures.find(name);
    if (it == textures.end()) {
        std::cerr << "Blad: Nie znaleziono tekstury: " << name << std::endl;
        static sf::Texture empty;
        return empty;
    }
    return it->second;
}

sf::SoundBuffer& ResourceManager::getSoundBuffer(const std::string& name) {
    auto it = soundBuffers.find(name);
    if (it == soundBuffers.end()) {
        std::cerr << "Blad: Nie znaleziono dzwieku: " << name << std::endl;
        static sf::SoundBuffer empty;
        return empty;
    }
    return it->second;
}

sf::Font& ResourceManager::getFont() {
    return font;
}
