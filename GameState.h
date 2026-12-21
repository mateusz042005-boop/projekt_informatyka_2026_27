#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <string>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include "Types.h"

struct BlockData {
    float x;
    float y;
    int hp;
};

class GameState {
private:
    Vec2 paddlePosition{0.f, 0.f};
    Vec2 ballPosition{0.f, 0.f};
    Vec2 ballVelocity{0.f, 0.f};
    int score = 0;
    std::vector<BlockData> blocks;

public:
    GameState() = default;
    GameState(const Paletka& p, const Pilka& b, const std::vector<Stone>& stones, int currentScore = 0);

    void capture(const Paletka& p, const Pilka& b, const std::vector<Stone>& stones, int currentScore = 0);
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, Vec2 blockSize) const;

    Vec2 getPaddlePosition() const { return paddlePosition; }
    Vec2 getBallPosition() const { return ballPosition; }
    Vec2 getBallVelocity() const { return ballVelocity; }
    int getScore() const { return score; }
    const std::vector<BlockData>& getBlocks() const { return blocks; }
};

#endif