#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include <string>

struct BlockData {
    float x, y;
    int hp;
};

class GameState {
private:
    sf::Vector2f paddlePosition{0.f, 0.f};
    sf::Vector2f ballPosition{0.f, 0.f};
    sf::Vector2f ballVelocity{0.f, 0.f};
    std::vector<BlockData> blocks;

public:
    GameState() = default;
    GameState(const Paletka& p, const Pilka& b, const std::vector<Stone>& stones);

    void capture(const Paletka& p, const Pilka& b, const std::vector<Stone>& stones);

    sf::Vector2f getPaddlePosition() const { return paddlePosition; }
    sf::Vector2f getBallPosition() const { return ballPosition; }
    sf::Vector2f getBallVelocity() const { return ballVelocity; }
    const std::vector<BlockData>& getBlocks() const { return blocks; }

    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, sf::Vector2f blockSize) const;
};