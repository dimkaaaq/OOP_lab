#include "save/SaveManager.hpp"
#include "core/Robot.hpp"
#include "core/World.hpp"
#include "core/Field.hpp"
#include "core/Cell.hpp"
#include <fstream>
#include <iostream>
#include <sstream>

bool SaveManager::Save(const std::string& filename, int level, int gameMode, const Robot& player, const World& world, const std::vector<std::string>& playerAbilities) {
    std::ofstream file(filename);
    if (!file.is_open()) return false;

    file << "GameMode: " << gameMode << "\n";
    file << "Level: " << level << "\n";
    file << "PlayerHP: " << player.GetHealth() << "\n";
    file << "PlayerMaxHP: " << player.GetMaxHealth() << "\n";
    file << "PlayerDamage: " << player.GetDamage() << "\n";
    file << "PlayerExp: " << player.GetExp() << "\n";
    file << "PlayerReqExp: " << player.GetRequiredExp() << "\n";
    file << "PlayerRank: " << player.GetRank() << "\n";
    file << "PlayerEnergy: " << player.GetEnergy() << "\n";
    file << "PlayerX: " << world.GetX(&player) << "\n";
    file << "PlayerY: " << world.GetY(&player) << "\n";

    file << "AbilityCount: " << playerAbilities.size() << "\n";
    for (const auto& ability : playerAbilities) {
        file << "Ability: " << ability << "\n";
    }

    for (int y = 0; y < world.GetField().GetHeight(); ++y) {
        for (int x = 0; x < world.GetField().GetWidth(); ++x) {
            if (!world.GetField().CanMoveTo(x, y)) {
                file << "Wall: " << x << " " << y << "\n";
            }
        }
    }
    
    file << "EnemyCount: " << world.GetEnemies().size() << "\n";
    for (Robot* enemy : world.GetEnemies()) {
        if (enemy->IsAlive()) {
            file << "Enemy: " << world.GetX(enemy) << " " << world.GetY(enemy) << " " << enemy->GetHealth() << "\n";
        }
    }

    file.close();
    return true;
}

bool SaveManager::Load(const std::string& filename, int& outLevel, int& outGameMode, Robot& player, World& world, Field& field, std::vector<Robot*>& enemies, int& outPlayerX, int& outPlayerY, std::vector<std::string>& outAbilities) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;

    std::string line;
    int loadedLevel = -1;
    int loadedMode = 1;
    bool hasPlayerData = false;
    
    outPlayerX = 0;
    outPlayerY = 0;
    outAbilities.clear();

    for (Robot* enemy : enemies) {
        delete enemy;
    }
    enemies.clear();
    world.ClearEnemies();

    for (int y = 0; y < field.GetHeight(); ++y) {
        for (int x = 0; x < field.GetWidth(); ++x) {
            field.RemoveObstacle(x, y);
            field.GetCellRef(x, y).ClearStatuses();
        }
    }

    while (std::getline(file, line)) {
        size_t pos = line.find(':');
        if (pos == std::string::npos) continue;

        std::string key = line.substr(0, pos);
        std::string value = line.substr(pos + 1);
        value.erase(0, value.find_first_not_of(" \t"));

        if (key == "GameMode") {
            loadedMode = std::stoi(value);
        } else if (key == "Level") {
            loadedLevel = std::stoi(value);
        } else if (key == "PlayerHP") {
            player.TakeDamage(player.GetHealth() - std::stoi(value));
            hasPlayerData = true;
        } else if (key == "PlayerEnergy") {
            player.RestoreEnergy(std::stoi(value) - player.GetEnergy());
        } else if (key == "PlayerX") {
            outPlayerX = std::stoi(value);
        } else if (key == "PlayerY") {
            outPlayerY = std::stoi(value);
        } else if (key == "PlayerRank") {
            player.SetRank(std::stoi(value));
        } else if (key == "PlayerDamage") {
            int loadedDmg = std::stoi(value);
            if (loadedDmg > player.GetDamage()) {
                player.IncreaseDamage(loadedDmg - player.GetDamage());
            }
        } else if (key == "Ability") {
            outAbilities.push_back(value);
        } else if (key == "Enemy") {
            std::stringstream ss(value);
            int ex, ey, ehp;
            ss >> ex >> ey >> ehp;
            
            Robot* enemy = new Robot(2, 30, 8, 100, 100, 2);
            enemy->TakeDamage(30 - ehp);
            enemies.push_back(enemy);
            world.AddEnemy(*enemy, ex, ey);
        } else if (key == "Wall") {
            std::stringstream ss(value);
            int wx, wy;
            ss >> wx >> wy;
            field.SetObstacle(wx, wy);
        }
    }
    file.close();

    if (loadedLevel == -1 || !hasPlayerData) {
        return false;
    }

    outLevel = loadedLevel;
    outGameMode = loadedMode;
    return true;
}