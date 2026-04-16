#ifndef __ANDROIDWINDOW_H__
#define __ANDROIDWINDOW_H__

#include <queue>

#include "Graphics/Window.h"
#include "AndroidEvents.h"

namespace Input {
class InputManager;
}

namespace Graphics {
class RendererBackend;
}

namespace illAndroid {
class AndroidWindow : public illGraphics::Window {
public:
	AndroidWindow(illInput::InputManager * inputManager)
        : illGraphics::Window(inputManager)/*,
        m_rendererBackend(NULL),
        m_inputManager(NULL)*/
    {}

    virtual ~AndroidWindow();

    void initialize(int screenWidth, int screenSize);
    void uninitialize();
    void resize(int screenWidth, int screenSize);
    void pollEvents();

    void pushInputEvent(const InputEvent& event);
    void setCurrentDeviceOrientaiton(const glm::mat3& orientation);

    /*void lock();
    void unlock();*/

    //TODO: this is done this way for now, but in the future don't do it this way.
    /*inline void setRenderer(illGraphics::RendererBackend * rendererBackend) {
        m_rendererBackend = rendererBackend;
    }

    inline void setInputManager(Input::InputManager * inputManager) {
        m_inputManager = inputManager;
    }

    inline void setResolution(const glm::uvec2&  resolution)  {
      	m_screenWidth = resolution.x;
      	m_screenHeight = resolution.y;
    }*/

private:
    //it'd be great to have intel TBB lockless queue right now
    pthread_mutex_t m_eventQueueLock;
    std::queue<InputEvent> m_eventQueue;

    glm::mat3 m_orientation;

    //TODO: for now it's hardcoded to have one of each of these
    //illGraphics::RendererBackend * m_rendererBackend;
    //Input::InputManager * m_inputManager;
};
}

#endif
