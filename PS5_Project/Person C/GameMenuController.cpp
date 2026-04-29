#include "GameMenuController.hpp"
#include "Scripts/ui_creator.hpp"
#include "input/input_manager.hpp"
#include "scene/scene_manager.hpp"

FRAMEWORK_NAMESPACE_BEGIN

GameMenuController::GameMenuController() : currentState{ gameMenu::MAIN_MENU }, currentButton{ 0 }
{
}

GameMenuController::~GameMenuController()
{

}

void GameMenuController::setup()
{
    // Main Menu
    {
        auto item_go = CreateImage("menu_main_bg.png");
        main_menu_go = item_go;

        // start button
        {
            auto btn_go = CreateImage("menu_main_start_unselected.png");
            main_menu_buttons[0] = btn_go;
        }

        // controls button
        {
            auto btn_go = CreateImage("menu_main_controls_unselected.png");
            main_menu_buttons[1] = btn_go;
        }

        utils::set_time_scale(0.000000000000000001f);
    }

    // controls menu
    {
        auto item_go = CreateImage("menu_controls.png");
        item_go->SetActive(false);
        controls_menu_go = item_go;
    }
}

void GameMenuController::setMenu(gameMenu new_state)
{
    switchMenu(new_state);
}

void GameMenuController::switchMenu(gameMenu new_state)
{
    if (new_state == currentState)
    {
        return;
    }
    currentState = new_state;

    disableUI();

    // enable certain ui based on menu state
    switch (new_state)
    {
    case gameMenu::NONE:
        //event_system->dispatch_event(missing_traces_game_event::RESET_GAME);
        //break;
        //utils::set_time_scale(1.f);
        SceneManager::Get().GetActiveScene()->StartScene();

        break;

    case gameMenu::MAIN_MENU:
        main_menu_go->SetActive(true);
        for (auto& go : main_menu_buttons)
        {
            go->SetActive(true);
        }
        //utils::set_time_scale(0.0000001f);
        break;

    case gameMenu::CONTROLS_MENU:
        controls_menu_go->SetActive(true);
        //utils::set_time_scale(0.0000001f);
        break;
    }
}
//
//void GameMenuController::Update(void)
//{
//    handle_inputs();
//}

void GameMenuController::disableUI()
{
    std::cout << "Disable";
    main_menu_go->SetActive(false);
    for (auto& go : main_menu_buttons)
    {
        go->SetActive(false);
    }

    controls_menu_go->SetActive(false);
    utils::set_time_scale(1);
    //for (auto& go : map_menu_go)
    //{
    //    go->set_active(false);
    //}

    //end_menu_go->set_active(false);

    //death_menu_go->set_active(false);

    //win_menu_go->set_active(false);
}

void GameMenuController::ChangeActiveButton()
{
    switch (currentState)
    {
    case gameMenu::MAIN_MENU:
    {
        std::string start_btn = "menu_main_start_unselected.png";
        std::string controls_btn = "menu_main_controls_unselected.png";

        if (currentButton == 0)
        {
            start_btn = "menu_main_start_selected.png";
        }
        else
        {
            controls_btn = "menu_main_controls_selected.png";
        }

        main_menu_buttons[0]->GetComponent<nypfw::SpriteRenderer>()->
            SetSprite(start_btn);
        main_menu_buttons[1]->GetComponent<nypfw::SpriteRenderer>()->
            SetSprite(controls_btn);
        break;
    }

    default:
        break;
    }
}

void GameMenuController::handle_inputs()
{
    switch (currentState)
    {
    case gameMenu::MAIN_MENU:
        if (nypfw::InputManager::Get().GetButtonClicked(
            nypfw::BUTTON_TYPE::CROSS))
        {
            switchMenu(currentButton == 0 ? gameMenu::NONE : gameMenu::CONTROLS_MENU);

            //nypfw::audio_manager::get().play_one_shot(
            //    "menu_button_select_sfx");
        }
        else if (nypfw::InputManager::Get().GetButtonClicked(
            nypfw::BUTTON_TYPE::UP))
        {
            currentButton -= 1;
            if (currentButton < 0)
            {
                currentButton = 1;
            }

            ChangeActiveButton();
        }
        else if (nypfw::InputManager::Get().GetButtonClicked(
            nypfw::BUTTON_TYPE::DOWN))
        {
            currentButton += 1;
            if (currentButton >= 2)
            {
                currentButton = 0;
            }

            ChangeActiveButton();
        }
        break;

    case gameMenu::CONTROLS_MENU:
        if (nypfw::InputManager::Get().GetButtonClicked(
            nypfw::BUTTON_TYPE::CIRCLE))
        {
            switchMenu(gameMenu::MAIN_MENU);
            //nypfw::audio_manager::get().play_one_shot(
            //    "menu_button_select_sfx");
        }
        break;
    }
}

//game_menu GameMenuController::get_current_menu() const
//{
//	return game_menu();
//}


FRAMEWORK_NAMESPACE_END