#include "Player.h"
#include "Constants.h"
#include "ResourceManager.h"

Player::Player(const sf::Vector2f& srodek)
    : shape(PROMIEN_GRACZA), currentDirection(Direction::Front),
      exploding(false), explosionFrame(0), explosionTimer(0.f), explosionDone(false) {
    shape.setOrigin(PROMIEN_GRACZA, PROMIEN_GRACZA);
    shape.setPosition(srodek.x, ROZMIAR_OKNA - ROZMIAR_OKNA / 5.f);
    shape.setTexture(&ResourceManager::getInstance().getTexture("STATEK_FRONT"));
}

void Player::update(float deltaCzas, bool leftTouched, bool rightTouched) {
    if (exploding) return;

    if (leftTouched && !rightTouched) {
        if (currentDirection != Direction::Left) {
            shape.setTexture(&ResourceManager::getInstance().getTexture("STATEK_LEFT"));
            currentDirection = Direction::Left;
        }
    } else if (rightTouched && !leftTouched) {
        if (currentDirection != Direction::Right) {
            shape.setTexture(&ResourceManager::getInstance().getTexture("STATEK_RIGHT"));
            currentDirection = Direction::Right;
        }
    } else {
        if (currentDirection != Direction::Front) {
            shape.setTexture(&ResourceManager::getInstance().getTexture("STATEK_FRONT"));
            currentDirection = Direction::Front;
        }
    }
}

void Player::draw(sf::RenderWindow& okno) {
    if (!exploding) {
        okno.draw(shape);
    }
}

void Player::startExplosion() {
    exploding = true;
    explosionFrame = 0;
    explosionTimer = 0.f;
    explosionDone = false;
}

bool Player::isExploding() const {
    return exploding;
}

void Player::updateExplosion(float deltaCzas) {
    if (!exploding || explosionDone) return;

    explosionTimer += deltaCzas;
    if (explosionTimer >= 0.1f) {
        explosionTimer = 0.f;
        explosionFrame++;
        if (explosionFrame >= 5) {
            explosionDone = true;
        }
    }
}

void Player::drawExplosion(sf::RenderWindow& okno) {
    if (!exploding || explosionDone) return;

    std::string texName = "explosion" + std::to_string(explosionFrame + 1);
    shape.setTexture(&ResourceManager::getInstance().getTexture(texName));
    okno.draw(shape);
}

bool Player::explosionFinished() const {
    return explosionDone;
}

sf::CircleShape& Player::getShape() {
    return shape;
}

Direction Player::getCurrentDirection() const {
    return currentDirection;
}
