#ifndef AS_MAIN_CONTROLLER_H__
#define AS_MAIN_CONTROLLER_H__

#include <cstdlib>
#include "../GameControllerBase.h"

namespace asGame {

struct Engine;

class MainController : public GameControllerBase {
public:
    enum class GameState {
        PREGAME_SPLASH,
        MAIN_MENU,
        GAME,

        TESTING
    };

    MainController(Engine * engine);

    virtual ~MainController() {
        delete m_subGame;
    }

    void update(float seconds) {
        if(m_subGame)
        {
            m_subGame->update(seconds);
        }
    }

    void updateSound(float seconds) {
        if(m_subGame)
        {
            m_subGame->updateSound(seconds);
        }
    }

    void render() {
        if(m_subGame)
        {
            m_subGame->render();
        }
    }
    
    void startTestGrounds();
    void startPreGameSplashScreen();
    void startMainMenu();
    void startGame();

private:
    inline void setSubGame(GameControllerBase * subGame) {
        delete m_subGame;
        m_subGame = subGame;
        update(1.0f);
    }
        
    GameState m_state;
    Engine * m_engine;
    GameControllerBase * m_subGame;
};

}

#endif
