#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>

enum class Direction { Front, Right, Left };

class Player {
public:
    Player(const sf::Vector2f& srodek);
    void update(float deltaCzas, bool leftTouched, bool rightTouched);
    void draw(sf::RenderWindow& okno);

    void startExplosion();
    bool isExploding() const;
    void updateExplosion(float deltaCzas);
    void drawExplosion(sf::RenderWindow& okno);
    bool explosionFinished() const;

    sf::CircleShape& getShape();
    Direction getCurrentDirection() const;

private:
    sf::CircleShape shape;
    Direction currentDirection;
    bool exploding;
    int explosionFrame;
    float explosionTimer;
    bool explosionDone;
};

#endif // PLAYER_H
