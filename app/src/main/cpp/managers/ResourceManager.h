#ifndef RESOURCE_MANAGER_H
#define RESOURCE_MANAGER_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <map>
#include <string>

class ResourceManager {
public:
    static ResourceManager& getInstance();

    bool loadAll();

    sf::Texture& getTexture(const std::string& name);
    sf::SoundBuffer& getSoundBuffer(const std::string& name);
    sf::Font& getFont();
    bool hasTexture(const std::string& name);

private:
    ResourceManager() = default;
    std::map<std::string, sf::Texture> textures;
    std::map<std::string, sf::SoundBuffer> soundBuffers;
    sf::Font font;

    bool loadTexture(const std::string& name, const std::string& path);
    bool loadSoundBuffer(const std::string& name, const std::string& path);
};

#endif // RESOURCE_MANAGER_H
