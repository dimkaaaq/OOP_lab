#ifndef ENDLESS_LEVEL_GENERATOR_HPP
#define ENDLESS_LEVEL_GENERATOR_HPP

#include "ILevelGenerator.hpp"

class EndlessLevelGenerator : public ILevelGenerator {
public:
    EndlessLevelGenerator();
    bool HasNextLevel() const override;
    void GenerateLevel(Field& field, std::vector<Robot*>& enemies) override;
    int GetCurrentLevelIndex() const override;
    std::vector<std::pair<int, int>> GetEnemyPositions() const override;
    std::pair<int, int> GetPlayerStartPosition() const override;
    void SetLevel(int level) override;
private:
    int currentLevel_;
};

#endif