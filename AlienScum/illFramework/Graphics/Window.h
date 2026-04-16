#ifndef ILL_WINDOW_H__
#define ILL_WINDOW_H__

#include <glm/glm.hpp>

namespace illInput {
class InputManager;
}

namespace illGraphics {

/**
 * Threw this class in to do mobile window management stuff
 */
class Window {
public:
    enum State {
        WIN_UNINITIALIZED,      ///<The window isn't ready for anything and must be initialized
        WIN_INITIALIZING,       ///<The window is currently initializing either for the first time or after a video mode change
        WIN_RESIZING,           ///<The window is currently resizing in windowed mode so a full restart isn't needed
        WIN_FULL,               ///<The window is fully ready for use in full screen mode
        WIN_WINDOWED            ///<The window is fully ready for use in windowed mode
    };

    Window(illInput::InputManager * inputManager)
        : m_state(WIN_UNINITIALIZED),
        m_inputManager(inputManager),

        m_screenWidth(0),
        m_screenHeight(0),
        m_aspectRatio(0.0f)
    {}

    virtual ~Window() {}

    /**
    Initializes a window.  This reinitializes all associated renderers and input managers.
    */
    virtual void initialize(int screenWidth, int screenHeight) = 0;

    /**
    Completely uninitializes a window.  This shuts down all associated renderers and input managers.
    */
    virtual void uninitialize() = 0;

    /**
    Call this when changing resolution without necessarily calling initialize().
    On Windows, resizing a window wouldn't require an initialize call.
    If in full screen or switching to full screen or out of fullscreen, any screen changes require a full reinitializing.
    */
    virtual void resize(int screenWidth, int screenHeight) = 0;

    /**
    Polls the window input events
    */
    virtual void pollEvents() = 0;

    virtual void beginFrame() {}
    virtual void endFrame() {}

    /**
    Returns the current state of the window.
    */
    inline State getState() const {
        return m_state;
    }

    inline glm::uvec2 getResolution() const {
        return glm::uvec2(m_screenWidth, m_screenHeight);
    }

    inline float getAspectRatio() const {
        return m_aspectRatio;
    }

protected:
    State m_state;

    illInput::InputManager * m_inputManager;
    int m_screenWidth;
    int m_screenHeight;
    float m_aspectRatio;
};

}

#endif
