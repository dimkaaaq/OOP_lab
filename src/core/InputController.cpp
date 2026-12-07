#include "core/InputController.hpp"

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

InputController::InputController() {
    LoadControls("assets/controls.txt");
}

Commands InputController::GetCommand() {
    std::string input;
    std::cin >> input;
    if (input.size() != 1) {
        return Commands::Invalid;
    }

    char key = input[0];
    if (key >= 'A' && key <= 'Z') key = key - 'A' + 'a'; 

    auto it = controls_.find(key);
    if (it != controls_.end()) { 
        return it->second;
    }
    return Commands::Invalid;
}

void InputController::SetDefaultControls() {
    controls_.clear();
    controls_['w'] = Commands::Up;
    controls_['s'] = Commands::Down;
    controls_['a'] = Commands::Left;
    controls_['d'] = Commands::Right;
    controls_['1'] = Commands::Ability1;
    controls_['2'] = Commands::Ability2;
    controls_['3'] = Commands::Ability3;
    controls_['4'] = Commands::Ability4;
    controls_['v'] = Commands::ToggleView;
    controls_['i'] = Commands::Inventory;
    controls_['q'] = Commands::ExitToMenu;
    controls_['k'] = Commands::SaveGame;  
}

Commands InputController::StringToCommand(const std::string& str) {
    if (str == "Up") return Commands::Up;
    if (str == "Down") return Commands::Down;
    if (str == "Left") return Commands::Left;
    if (str == "Right") return Commands::Right;
    if (str == "Ability1") return Commands::Ability1;
    if (str == "Ability2") return Commands::Ability2;
    if (str == "Ability3") return Commands::Ability3;
    if (str == "Ability4") return Commands::Ability4;
    if (str == "ToggleView") return Commands::ToggleView;
    if (str == "Inventory") return Commands::Inventory;
    if (str == "ExitToMenu") return Commands::ExitToMenu;
    if (str == "SaveGame") return Commands::SaveGame;
    return Commands::Invalid;
}

void InputController::LoadControls(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "[!] Файл конфигурации не найден. Управление определено автоматически. \n";
        SetDefaultControls();
        return;
    }

    std::map<char, Commands> tmp_controls;
    std::string line;
    bool is_valid = true;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        size_t pos = line.find('=');
        if (pos == std::string::npos) continue;

        std::string cmd_str = line.substr(0, pos);
        std::string key_str = line.substr(pos + 1);

        if (key_str.length() != 1) {
            is_valid = false;
            break;
        }
        char key = key_str[0];
        Commands cmd = StringToCommand(cmd_str);

        if (cmd == Commands::Invalid) {
            is_valid = false;
            break;
        }
        if (tmp_controls.find(key) != tmp_controls.end()) {
            is_valid = false;
            break; 
        }
        tmp_controls[key] = cmd;
    }
    file.close();

    if(is_valid && tmp_controls.size() >= 10) {
        controls_ = tmp_controls;
        std::cout << "[+] Конфигурация успешно загружена!\n";
    } else {
        std::cout << "[!] Файл конфигурации содержит ошибку либо не найден. Управление определено автоматически. \n";
        SetDefaultControls();
        return;
    }
    
}
