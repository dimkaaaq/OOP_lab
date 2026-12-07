#ifndef MENU_HPP
#define MENU_HPP

enum class MenuChoice {
    Campaign,
    RandomMode,
    EndlessGame,
    LoadGame,
    Exit, 
    Invalid
};

class Menu {
public:
    MenuChoice ShowMainMenu() const;
};

#endif