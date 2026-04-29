#pragma once
#include "core/game_object.hpp"
#include <memory>

FRAMEWORK_NAMESPACE_BEGIN

enum class gameMenu
{
    NONE,
    MAIN_MENU,
    CONTROLS_MENU,
};


class GameMenuController
{
public:
    
    GameMenuController();
    ~GameMenuController();

    void setup();
    void handle_inputs();
    void setMenu(gameMenu new_state);
    void switchMenu(gameMenu new_state);

private:
    void disableUI();
    void ChangeActiveButton();

    std::shared_ptr<nypfw::GameObject> main_menu_go;
    std::shared_ptr<nypfw::GameObject> main_menu_buttons[2];
    std::shared_ptr<nypfw::GameObject> controls_menu_go;

    gameMenu currentState;
    int currentButton;
};

FRAMEWORK_NAMESPACE_END
