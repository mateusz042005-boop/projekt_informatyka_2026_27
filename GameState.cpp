#include "GameState.h"
#include <fstream>
#include <iomanip>

GameState::GameState(const Paletka& p, const Pilka& b, const std::vector<Stone>& stones, int currentScore)
{
    capture(p, b, stones, currentScore);
}

void GameState::capture(const Paletka& p, const Pilka& b, const std::vector<Stone>& stones, int currentScore)
{
    paddlePosition = p.getPosition();
    ballPosition = b.getPosition();
    ballVelocity = b.getVelocity();
    score = currentScore;

    blocks.clear();
    blocks.reserve(stones.size());
    for (const auto& stone : stones)
    {
        if (stone.getHP() > 0)
        {
            Vec2 pos = stone.getPosition();
            blocks.push_back({pos.x, pos.y, stone.getHP()});
        }
    }
}

bool GameState::saveToFile(const std::string& filename) const
{
    std::ofstream file(filename);
    if (!file)
    {
        return false;
    }

    file << std::fixed << std::setprecision(2);

    file << std::left << std::setw(14) << ""
         << std::right << std::setw(8) << "[x]"
         << std::setw(8) << "[y]"
         << std::setw(8) << "[Vx]"
         << std::setw(8) << "[Vy]" << "\n";

    file << std::left << std::setw(14) << "PADDLE"
         << std::right << std::setw(8) << paddlePosition.x
         << std::setw(8) << paddlePosition.y << "\n";

    file << std::left << std::setw(14) << "BALL"
         << std::right << std::setw(8) << ballPosition.x
         << std::setw(8) << ballPosition.y
         << std::setw(8) << ballVelocity.x
         << std::setw(8) << ballVelocity.y << "\n";

    file << std::left << std::setw(14) << "SCORE"
         << std::right << std::setw(8) << score << "\n";

    file << std::left << std::setw(14) << "BLOCKS_COUNT"
         << std::right << std::setw(8) << blocks.size() << "\n\n";

    file << std::right << std::setw(8) << "x" << std::setw(8) << "y" << std::setw(6) << "hp\n";

    for (const auto& block : blocks)
    {
        file << std::right
             << std::setw(8) << block.x
             << std::setw(8) << block.y
             << std::setw(5) << block.hp << "\n";
    }

    return static_cast<bool>(file);
}

bool GameState::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file)
    {
        return false;
    }

    std::string c1, c2, c3, c4;
    if (!(file >> c1 >> c2 >> c3 >> c4))
    {
        return false;
    }

    std::string label;
    Vec2 tempPaddlePos{0.f, 0.f};
    Vec2 tempBallPos{0.f, 0.f};
    Vec2 tempBallVel{0.f, 0.f};
    int tempScore = 0;

    if (!(file >> label >> tempPaddlePos.x >> tempPaddlePos.y) || label != "PADDLE")
    {
        return false;
    }

    if (!(file >> label >> tempBallPos.x >> tempBallPos.y >> tempBallVel.x >> tempBallVel.y) || label != "BALL")
    {
        return false;
    }

    if (!(file >> label >> tempScore) || label != "SCORE" || tempScore < 0)
    {
        return false;
    }

    int blocksCount = 0;
    if (!(file >> label >> blocksCount) || label != "BLOCKS_COUNT" || blocksCount < 0)
    {
        return false;
    }

    std::string h1, h2, h3;
    if (!(file >> h1 >> h2 >> h3))
    {
        return false;
    }

    std::vector<BlockData> tempBlocks;
    tempBlocks.reserve(static_cast<std::size_t>(blocksCount));
    for (int i = 0; i < blocksCount; ++i)
    {
        float x = 0.f, y = 0.f;
        int hp = 0;
        if (!(file >> x >> y >> hp) || hp <= 0)
        {
            return false;
        }
        tempBlocks.push_back({x, y, hp});
    }

    paddlePosition = tempPaddlePos;
    ballPosition = tempBallPos;
    ballVelocity = tempBallVel;
    score = tempScore;
    blocks = tempBlocks;
    return true;
}

void GameState::apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, Vec2 blockSize) const
{
    p.setPosition(paddlePosition);
    b.reset(ballPosition, ballVelocity);

    stones.clear();
    stones.reserve(blocks.size());
    for (const auto& data : blocks)
    {
        stones.emplace_back(Vec2{data.x, data.y}, blockSize, data.hp);
    }
}