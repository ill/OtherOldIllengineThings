#include "MainController.h"
#include "../Engine.h"
#include "../../illFrameWork/Input/InputManager.h"

#include "TestGrounds/TestGroundsController.h"
#include "SinglePlayer/SinglePlayerController.h"

namespace asGame {

MainController::MainController(Engine * engine)
    : GameControllerBase(),
    m_engine(engine),
    m_subGame(NULL)
{
    startGame();
    //startTestGrounds();
}

void MainController::startTestGrounds() {
    m_state = GameState::TESTING;
    setSubGame(new TestGroundsController(m_engine));
}

void MainController::startPreGameSplashScreen() {
    m_state = GameState::PREGAME_SPLASH;
    //setSubGame(new MainMenuController(m_engine));
}

void MainController::startMainMenu() {
    m_state = GameState::MAIN_MENU;
    //setSubGame(new MainMenuController(m_engine));
}

void MainController::startGame() {
    m_state = GameState::GAME;
    setSubGame(new SinglePlayerController(m_engine));
}

}
