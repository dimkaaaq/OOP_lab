#ifndef CONTROLLER_HPP
#define CONTROLLER_HPP

#include <string>
#include <map>

enum class Commands {
    Up, Down, Left, Right,
    Ability1, Ability2, Ability3, Ability4,
    ToggleView,
    Inventory,
    ExitToMenu,
    SaveGame,
    Invalid
};

class InputController {
public:
    InputController();
    Commands GetCommand();
private:
    std::map<char, Commands> controls_;
    void LoadControls(const std::string& filename);
    void SetDefaultControls();
    std::string CommandToString(Commands cmd);
    Commands StringToCommand(const std::string& str);
};


#endif