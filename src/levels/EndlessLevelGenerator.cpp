#include "levels/EndlessLevelGenerator.hpp"
#include "core/Field.hpp"
#include "core/Robot.hpp"

EndlessLevelGenerator::EndlessLevelGenerator() 
    : currentLevel_(0) {}

bool EndlessLevelGenerator::HasNextLevel() const {
    return true;
}

void EndlessLevelGenerator::GenerateLevel(Field& field, std::vector<Robot*>& enemies) {
    currentLevel_++;
    
    field.Regenerate();
    
    enemies.clear();

    int enemyCount = currentLevel_ + 1; 
    int enemyHealth = 30 + (currentLevel_ * 10);

    for (int i = 0; i < enemyCount; ++i) {
        Robot* enemy = new Robot(2, enemyHealth, 8, 100, 100, 2);
        enemies.push_back(enemy);
    }
}

int EndlessLevelGenerator::GetCurrentLevelIndex() const {
    return currentLevel_;
}

std::vector<std::pair<int, int>> EndlessLevelGenerator::GetEnemyPositions() const {
    return {};
}

std::pair<int, int> EndlessLevelGenerator::GetPlayerStartPosition() const {
    return {0, 0}; 
}

void EndlessLevelGenerator::SetLevel(int level) {
    currentLevel_ = level;
}

