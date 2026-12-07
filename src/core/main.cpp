#include <iostream>
#include <fstream>

#include "ui/Menu.hpp"
#include "ui/Renderer.hpp"
#include "core/InputController.hpp"
#include "core/Game.hpp"

#include "levels/FileLevelGenerator.hpp"
#include "levels/RandomLevelGenerator.hpp"
#include "levels/EndlessLevelGenerator.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout << std::unitbuf;

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(h, &mode);
    SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif

    Menu menu;
    InputController input;

    while (true) {
        MenuChoice choice = menu.ShowMainMenu();

        if (choice == MenuChoice::Exit) {
            break;
        } 
        else if (choice == MenuChoice::Campaign) {
            FileLevelGenerator generator("assets/level", 3);
            Renderer renderer;
            Game<FileLevelGenerator> game(generator, renderer, input, 1); // mode 1 - Campaign
            game.Run();
            
            std::cout << "\nНажмите Enter, чтобы вернуться в меню...";
            std::cin.get(); std::cin.get();
        }
        else if (choice == MenuChoice::RandomMode) {
            RandomLevelGenerator generator(3);
            Renderer renderer;
            Game<RandomLevelGenerator> game(generator, renderer, input, 2); // mode 2 - Random
            game.Run();
            
            std::cout << "\nНажмите Enter, чтобы вернуться в меню...";
            std::cin.get(); std::cin.get();
        }
        else if (choice == MenuChoice::EndlessGame) {
            EndlessLevelGenerator generator;
            Renderer renderer;
            Game<EndlessLevelGenerator> game(generator, renderer, input, 3); // mode 3 - Endless
            game.Run();
            
            std::cout << "\nНажмите Enter, чтобы вернуться в меню...";
            std::cin.get(); std::cin.get();
        }
        else if (choice == MenuChoice::LoadGame) {
            // Читаем режим из файла сохранения
            std::ifstream file("assets/save.txt");
            int savedMode = 1;
            std::string line;
            while (std::getline(file, line)) {
                if (line.find("GameMode:") == 0) {
                    savedMode = std::stoi(line.substr(9));
                    break;
                }
            }
            file.close();

            Renderer renderer;

            if (savedMode == 1) {
                FileLevelGenerator generator("assets/level", 3);
                Game<FileLevelGenerator> game(generator, renderer, input, 1);
                if (game.LoadGame("assets/save.txt")) game.Run();
            } 
            else if (savedMode == 2) {
                RandomLevelGenerator generator(3);
                Game<RandomLevelGenerator> game(generator, renderer, input, 2);
                if (game.LoadGame("assets/save.txt")) game.Run();
            }
            else if (savedMode == 3) {
                EndlessLevelGenerator generator;
                Game<EndlessLevelGenerator> game(generator, renderer, input, 3);
                if (game.LoadGame("assets/save.txt")) game.Run();
            }

            std::cout << "\nНажмите Enter, чтобы вернуться в меню...";
            std::cin.get(); std::cin.get();
        }
        else {
            std::cout << "\nНеверный выбор. Нажмите Enter...";
            std::cin.get(); std::cin.get();
        }
    }

    return 0;
}