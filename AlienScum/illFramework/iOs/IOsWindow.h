#ifndef ILL_IOS_WINDOW_H__
#define ILL_IOS_WINDOW_H__

#include "Graphics/Window.h"
#include "IOsEvents.h"
#include <queue>
#include <cstring>
#include <glm/gtx/quaternion.hpp>

namespace Input {
class InputManager;
}

namespace Graphics {
class RendererBackend;
}

namespace illIOs {
class IOsWindow : public illGraphics::Window {
public:
	IOsWindow(illInput::InputManager * inputManager)
        : illGraphics::Window(inputManager)
    {}

    virtual ~IOsWindow();

    virtual void initialize(int screenWidth, int screenHeight);
    virtual void uninitialize();
    virtual void resize(int screenWidth, int screenHeight);
    virtual void pollEvents();

    //TODO: some of this code is duplicated in android window, refactor later
    void pushInputEvent(const InputEvent& event);
    void setCurrentDeviceOrientaiton(const glm::mat3& orientation);
    
    /**
     Call to reset the reference frame for the phone direction
     */
    void resetOrientationReferenceFrame();

private:
    std::queue<InputEvent> m_eventQueue;
    
    glm::quat m_deviceRotation;
    
    glm::vec3 m_deviceOffset;
    
    glm::vec3 m_deviceVelocity;
    glm::vec3 m_previousAccel;
    
    glm::quat m_rotationReference;
    
    //pointers to the Objective C gesture recognizers
    void * m_motionManager;
    void * m_tapRecognizer;
    void * m_panRecognizer;
    
    //the objective C gesture recognizer callback object
    void * m_receiver;
};
}

#endif
