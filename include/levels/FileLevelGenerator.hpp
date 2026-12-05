#ifndef FILE_LEVEL_GENERATOR_HPP
#define FILE_LEVEL_GENERATOR_HPP

#include "ILevelGenerator.hpp"
#include <string>

class FileLevelGenerator : public ILevelGenerator {
public:
    FileLevelGenerator(const std::string& basePath, int maxLevels);
    
    bool HasNextLevel() const override;
    void GenerateLevel(Field& field, std::vector<Robot*>& enemies) override;
    int GetCurrentLevelIndex() const override;
    std::vector<std::pair<int, int>> GetEnemyPositions() const override;

    std::pair<int, int> GetPlayerStartPosition() const override;
    void SetLevel(int level) override;
private:
    std::string basePath_;
    int maxLevels_;
    int currentLevel_;
    std::vector<std::pair<int, int>> enemyPositions_;
    std::pair<int, int> playerStartPos_;
};

#endif