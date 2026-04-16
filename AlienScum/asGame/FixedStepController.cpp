#include <stdint.h>
#include <chrono>
#include <thread>

#include "FixedStepController.h"
#include "GameControllerBase.h"

#include "Engine.h"
#include "../illFramework/Graphics/Window.h"
#include "../illFramework/Graphics/API/GraphicsBackend.h"
#include "../illFramework/Logging/logging.h"

namespace asGame {

const float STEP_SIZE = 1.0f / 60.0f;     //makes application run at a base FPS of 60
const int MAX_STEPS = 10;

FixedStepController::FixedStepController(GameControllerBase * gameController, Engine * engine) 
    : m_gameController(gameController),
    m_engine(engine),
    m_timeAccumulator(0.0f)
{
    resetTime();
}

void FixedStepController::resetTime() {
    m_lastLoopTime = std::chrono::steady_clock::now();
}

void FixedStepController::update() {
    LOG_DEBUG("App loop Window: %p", m_engine->m_window);

    //poll input events from the game's window
    m_engine->m_window->pollEvents();
    /*glfwPollEvents();
    if(glfwWindowShouldClose(m_engine->m_window->getGlfwWindow())) {
        m_state = State::APPST_EXITING;
        break;
    }*/

    LOG_DEBUG("Polled Events");

    //compute time since last game loop
    std::chrono::steady_clock::time_point currentLoopTime = std::chrono::steady_clock::now();
    float seconds = (float) (std::chrono::duration_cast<std::chrono::milliseconds>(currentLoopTime - m_lastLoopTime).count()
         * std::chrono::milliseconds::period::num) / (float) (std::chrono::milliseconds::period::den);
    m_lastLoopTime = currentLoopTime;
    m_timeAccumulator += seconds;

    int steps = 0;

    //run the game loop with a fixed step
    while(m_timeAccumulator > STEP_SIZE && steps++ < MAX_STEPS) {
        //LOG_DEBUG("Update game");

        m_timeAccumulator -= STEP_SIZE;

        LOG_DEBUG("Update game");
		
        m_gameController->update(STEP_SIZE);
    }

    /////////////////////
    //update sound
    //m_gameController->updateSound(seconds);
}
    
void FixedStepController::render() {
    /////////////////////
    //draw screen
    m_engine->m_window->beginFrame();
    LOG_DEBUG("Render game");
    
    m_engine->m_graphicsBackend->beginFrame();
    
    m_gameController->render();
    
    m_engine->m_graphicsBackend->endFrame();

    m_engine->m_window->endFrame();

    //force delay 1 ms to avoid precision issues
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
}

}
