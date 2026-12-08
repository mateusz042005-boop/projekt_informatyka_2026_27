#include "GameState.h"
#include <fstream>

GameState::GameState(const Paletka& p, const Pilka& b, const std::vector<Stone>& stones) {
    capture(p, b, stones);
}

void GameState::capture(const Paletka& p, const Pilka& b, const std::vector<Stone>& stones) {
    paddlePosition = p.getPosition();
    ballPosition = b.getPosition();
    ballVelocity = b.getVelocity();

    blocks.clear();
    blocks.reserve(stones.size());
    for (const auto& stone : stones) {
        if (stone.getHP() > 0) {
            sf::Vector2f pos = stone.getPosition();
            blocks.push_back({pos.x, pos.y, stone.getHP()});
        }
    }
}

bool GameState::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    file << std::fixed << std::setprecision(2);

    file << std::left << std::setw(14) << "PADDLE"
         << std::right << std::setw(8) << paddlePosition.x
         << std::setw(8) << paddlePosition.y << "\n";

    file << std::left << std::setw(14) << "BALL"
         << std::right << std::setw(8) << ballPosition.x
         << std::setw(8) << ballPosition.y
         << std::setw(8) << ballVelocity.x
         << std::setw(8) << ballVelocity.y << "\n\n";

    file << std::left << std::setw(14) << "BLOCKS_COUNT"
         << std::right << std::setw(8) << blocks.size() << "\n";

    file << std::right << std::setw(8) << "x" << std::setw(8) << "y" << std::setw(6) << "hp\n";

    for (const auto& block : blocks) {
        file << std::right
             << std::setw(8) << block.x
             << std::setw(8) << block.y
             << std::setw(5) << block.hp << "\n";
    }

    file.close();
    return true;
}

bool GameState::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    std::string label;

    if (!(file >> label >> paddlePosition.x >> paddlePosition.y) || label != "PADDLE") {
        return false;
    }

    if (!(file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y) || label != "BALL") {
        return false;
    }

    int blocksCount = 0;
    if (!(file >> label >> blocksCount) || label != "BLOCKS_COUNT" || blocksCount < 0) {
        return false;
    }

    std::string h1, h2, h3;
    file >> h1 >> h2 >> h3;

    blocks.clear();
    blocks.reserve(static_cast<std::size_t>(blocksCount));
    for (int i = 0; i < blocksCount; ++i) {
        float x = 0.f, y = 0.f;
        int hp = 0;
        if (!(file >> x >> y >> hp)) {
            return false;
        }
        blocks.push_back({x, y, hp});
    }

    file.close();
    return true;
}

void GameState::apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, sf::Vector2f blockSize) const {
    p.setPosition(paddlePosition);
    b.reset(ballPosition, ballVelocity);

    stones.clear();
    stones.reserve(blocks.size());
    for (const auto& data : blocks) {
        stones.emplace_back(sf::Vector2f(data.x, data.y), blockSize, data.hp);
    }
}