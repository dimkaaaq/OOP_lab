#ifndef GAME_HPP
#define GAME_HPP

#include <vector>
#include "Field.hpp"
#include "Robot.hpp"
#include "World.hpp"
#include "EntityController.hpp"
#include "Renderer.hpp"
#include "InputController.hpp"

#include "abilities/HealAbility.hpp"
#include "abilities/MeleeAbility.hpp"
#include "abilities/RangeAbility.hpp"
#include "abilities/TeleportAbility.hpp"

#include "save/SaveManager.hpp"

#include <iostream>

template <typename LevelGenerator>
class Game {
public:
    Game(LevelGenerator& generator, Renderer& renderer, InputController& input, int gameMode)
        : generator_(generator), renderer_(renderer), input_(input), gameMode_(gameMode),
        field_(30, 20),
        player_(1, 40, 10, 100, 100, 2),
        world_(field_),
        controller_(world_, input_) {} 

    void NextLevel() {
        world_.ClearEnemies();
        for (Robot* enemy : enemies_) {
            delete enemy;
        }
        enemies_.clear();

        generator_.GenerateLevel(field_, enemies_);
        auto start = generator_.GetPlayerStartPosition();

        int start_x = start.first;
        int start_y = start.second;
        field_.RemoveObstacle(start_x, start_y); 
        world_.AddPlayer(player_, start_x, start_y);

        controller_.UpdateVision();
        
        auto positions = generator_.GetEnemyPositions();

        for (size_t i = 0; i < enemies_.size(); ++i) {
            int spawn_x, spawn_y;
            bool found = false;
            
            if (i < positions.size()) {
                spawn_x = positions[i].first;
                spawn_y = positions[i].second;

                if (field_.CanMoveTo(spawn_x, spawn_y) && world_.GetRobotAt(spawn_x, spawn_y) == nullptr) {
                    found = true;
                }
            }
            
            if (!found) {
                for (int tries = 0; tries < 100; ++tries) {
                    spawn_x = rand() % field_.GetWidth();
                    spawn_y = rand() % field_.GetHeight();
                    
                    if (field_.CanMoveTo(spawn_x, spawn_y) && world_.GetRobotAt(spawn_x, spawn_y) == nullptr) {
                        found = true;
                        break;
                    }
                }
            }
            
            if (found) {
                world_.AddEnemy(*enemies_[i], spawn_x, spawn_y);
            }
        }
        
        player_.RestoreEnergy(player_.GetMaxEnergy());
        player_.ClearStatuses();
    }

    void HandleRankUp() {
        Robot& player = world_.GetPlayer();

        while (player.GetPendingRankUps() > 0) {
            std::cout << "\n====| ПОВЫШЕНИЕ РАНГА! |====\n\n";
            std::cout << "0. Получить новую способность\n";

            for (int i = 0; i < player.GetAbilityCount(); ++i) {
                std::cout << i + 1 << ". Улучшить: " << player.GetAbilityName(i) << " (Lvl " << player.GetAbilityLevel(i) << ")\n";
            }

            int choice;
            std::cout << "Ваш выбор: ";
            if (!(std::cin >> choice)) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                continue;
            }

            if (choice == 0) {
                if (player.GetAbilityCount() >= 4) {
                    std::cout << "У вас уже есть все способности. Выберите улучшение\n";
                    continue;
                }
                std::cout << "Выберите новую: 1-Heal, 2-Melee, 3-Range, 4-Teleport: ";
                if (!(std::cin >> choice)) {
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                    continue;
                }
                if (choice == 1) player.AddAbility(std::make_shared<HealAbility>());
                else if (choice == 2) player.AddAbility(std::make_shared<MeleeAbility>(world_));
                else if (choice == 3) player.AddAbility(std::make_shared<RangeAbility>(world_));
                else if (choice == 4) player.AddAbility(std::make_shared<TeleportAbility>(world_));
            } else {
                if (choice > 0 && choice <= player.GetAbilityCount()) {
                    player.UpgradeAbility(choice - 1);
                    std::cout << "Способность улучшена!\n";
                }
            }
            player.DecreasePendingRankUps();
        }
    }
    
    void Run() {
        if (!isLoaded_) {
            NextLevel();
        } else {
            isLoaded_ = false;
        }

        while (true) {
            renderer_.ClearScreen();
            renderer_.Render(world_, controller_.GetVision(), currentViewMode_, generator_.GetCurrentLevelIndex());

            int result = controller_.PlayerTurn();

            if (result == -1) {
                int mode = static_cast<int>(currentViewMode_);
                mode = (mode + 1) % 4;
                currentViewMode_ = static_cast<ViewMode>(mode);
                continue;
            }
            if (result == -2) break;
            if (result == -3) {
                SaveGame();
                continue;
            }

            if (world_.GetPlayer().GetPendingRankUps() > 0) {
                HandleRankUp();
            }

            if (result == 1) {
                controller_.EnemyTurn();
                controller_.RestoreEnergy();
                controller_.UpdateVision();
            }

            if (!player_.IsAlive()) {
                renderer_.ClearScreen();
                renderer_.RenderResult(false);
                break;
            }

            if (controller_.IsPlayerWin()) {
                if (generator_.HasNextLevel()) {
                    NextLevel();
                } else {
                    renderer_.ClearScreen();
                    renderer_.RenderResult(true);
                    break;
                }
            }
        }
    }

    void SaveGame() {
        std::vector<std::string> abilities;
        for (int i = 0; i < player_.GetAbilityCount(); i++) {
            abilities.push_back(player_.GetAbilityName(i));
        }
        if (SaveManager::Save("assets/save.txt", generator_.GetCurrentLevelIndex(), gameMode_, player_, world_, abilities)) {
            std::cout << "[+] Игра успешно сохранена.\n";
        } else {
            std::cout << "[-] Ошибка сохранения!\n";
        }
    }

    bool LoadGame(const std::string& filename) {
        int loadedLevel = 0;
        int loadedMode = 0;
        int px = 0, py = 0;
        std::vector<std::string> abilities;
        
        if (SaveManager::Load(filename, loadedLevel, loadedMode, player_, world_, field_, enemies_, px, py, abilities)) {
            generator_.SetLevel(loadedLevel);
            world_.AddPlayer(player_, px, py);
            
            for (const auto& abilityName : abilities) {
                if (abilityName == "Heal") player_.AddAbility(std::make_shared<HealAbility>());
                else if (abilityName == "Melee Strike") player_.AddAbility(std::make_shared<MeleeAbility>(world_));
                else if (abilityName == "Range Attack") player_.AddAbility(std::make_shared<RangeAbility>(world_));
                else if (abilityName == "Teleportation") player_.AddAbility(std::make_shared<TeleportAbility>(world_));
            }
            
            isLoaded_ = true;
            controller_.UpdateVision();
            return true;
        }
        return false;
    }

private:
    LevelGenerator& generator_;
    Renderer& renderer_;
    InputController& input_;

    int gameMode_;
    Field field_;
    Robot player_;
    ViewMode currentViewMode_ = ViewMode::Standard;
    
    std::vector<Robot*> enemies_;
    World world_;
    EntityController controller_;

    bool isLoaded_ = false;
};

#endif