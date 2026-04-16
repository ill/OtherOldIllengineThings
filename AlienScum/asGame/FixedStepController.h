#ifndef AS_FIXED_STEP_CONTROLLER_H_
#define AS_FIXED_STEP_CONTROLLER_H_

#include <chrono>

namespace asGame {
class GameControllerBase;
struct Engine;

class FixedStepController {
public:
    FixedStepController(GameControllerBase * gameController, Engine * engine);
    ~FixedStepController() {}

    /**
     * Call this after some long operation like loading to make the game not freak out and think that many milliseconds went by.
     * This resets the last loop time to the current time.
     */
    void resetTime();
    void update();
    void render();
    
private:
    GameControllerBase * m_gameController;
    Engine * m_engine;

    float m_timeAccumulator;
    std::chrono::steady_clock::time_point m_lastLoopTime;
};

}

#endif
