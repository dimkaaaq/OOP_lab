#ifndef SAVE_MANAGER_HPP
#define SAVE_MANAGER_HPP

#include <string>
#include <vector>

class Robot;
class World;
class Field;

class SaveManager {
public:
    static bool Save(const std::string& filename, int level, int gameMode, const Robot& player, const World& world, const std::vector<std::string>& playerAbilities);
    static bool Load(const std::string& filename, int& outLevel, int& outGameMode, Robot& player, World& world, Field& field, std::vector<Robot*>& enemies, int& outPlayerX, int& outPlayerY, std::vector<std::string>& outAbilities);
};

#endif