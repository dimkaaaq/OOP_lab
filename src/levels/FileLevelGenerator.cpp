#include "levels/FileLevelGenerator.hpp"
#include "core/Field.hpp"
#include "core/Robot.hpp"
#include <fstream>
#include <iostream>

#include "statuses/BurnStatus.hpp"
#include "statuses/SlowStatus.hpp"
#include "statuses/ShieldStatus.hpp"
#include "statuses/OverloadStatus.hpp"
#include "statuses/LootStatus.hpp"

FileLevelGenerator::FileLevelGenerator(const std::string& basePath, int maxLevels) 
    : basePath_(basePath), maxLevels_(maxLevels), currentLevel_(0) {}

bool FileLevelGenerator::HasNextLevel() const {
    return currentLevel_ < maxLevels_;
}

void FileLevelGenerator::GenerateLevel(Field& field, std::vector<Robot*>& enemies) {
    playerStartPos_ = {0, 0};
    currentLevel_++;
    enemies.clear();
    enemyPositions_.clear();

    std::string filename = basePath_ + std::to_string(currentLevel_) + ".txt";

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл " << filename << "\n";
        return;
    }

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line)) {
        lines.push_back(line);
    }
    file.close();

    int height = lines.size();
    int width = lines[0].size();

    for (int y = 0; y < field.GetHeight(); ++y) {
        for (int x = 0; x < field.GetWidth(); ++x) {
            field.RemoveObstacle(x, y);
        }
    }

    for (int row = 0; row < height; ++row) {
        for (int col = 0; col < width; ++col) {
            int field_y = (height - 1) - row;
            int field_x = col;

            char c = lines[row][col];
            
            if (c == '#') {
                field.SetObstacle(field_x, field_y);
            } else if (c == 'E') {
                Robot* enemy = new Robot(2, 30, 8, 100, 100, 2);
                enemies.push_back(enemy);
                enemyPositions_.push_back({field_x, field_y});
            } else if (c == 'P') {
                playerStartPos_ = {field_x, field_y};
            } else if (c == '!') {
                field.GetCellRef(field_x, field_y).AddStatus(std::make_shared<BurnStatus>(3, 5));
            } else if (c == '%') {
                field.GetCellRef(field_x, field_y).AddStatus(std::make_shared<SlowStatus>(2));
            } else if (c == 'S') {
                field.GetCellRef(field_x, field_y).AddStatus(std::make_shared<ShieldStatus>(10));
            } else if (c == '?') {
                field.GetCellRef(field_x, field_y).AddStatus(std::make_shared<OverloadStatus>());
            } else if (c == '$') {
                field.GetCellRef(field_x, field_y).AddStatus(std::make_shared<LootStatus>());
            }
        }
    }
}

int FileLevelGenerator::GetCurrentLevelIndex() const {
    return currentLevel_;
}

std::vector<std::pair<int, int>> FileLevelGenerator::GetEnemyPositions() const {
    return enemyPositions_;
}

std::pair<int, int> FileLevelGenerator::GetPlayerStartPosition() const {
    return playerStartPos_;
}

void FileLevelGenerator::SetLevel(int level) {
    currentLevel_ = level;
}