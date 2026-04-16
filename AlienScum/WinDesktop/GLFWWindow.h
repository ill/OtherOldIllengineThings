
#pragma once

#include <iostream>

#include "../illFramework/Graphics/Window.h"
#include "../illFramework/Graphics/API/GlCommon/glInclude.h"

#include <GL/glew.h>
#include <GLFW/glfw3.h>


class GLFWWindow : public illGraphics::Window
{

public:

	GLFWWindow(illInput::InputManager * inputManager)
		: illGraphics::Window(inputManager)
	{
		GLFWWindow::inputManager = m_inputManager;
	}

    /**
      * Initializes a window.  This reinitializes all associated renderers and input managers.
      */
    virtual void initialize(int screenWidth, int screenHeight)
	{
		if (! glfwInit())
		{
			std::cerr << "Error initializing glfw! " << std::endl;
		}

		if (! (handle = glfwCreateWindow(screenWidth, screenHeight, "alien-scum", 0, 0)))
		{
			std::cerr << "Error creating glfw window! " << std::endl;
		}

		glfwMakeContextCurrent(handle);
		glfwSetWindowUserPointer(handle, this);

		GLenum err = glewInit();
		if (GLEW_OK != err)
		{
			std::cerr << "Error initializing glew! " << std::endl;
		}

		m_screenWidth = screenWidth;
		m_screenHeight = screenHeight;
		m_aspectRatio = (float) screenWidth / (float) screenHeight;

		{
			double x;
			double y;

			glfwGetCursorPos(handle, &x, &y);

			m_lastMousePos.x = (int) x;
			m_lastMousePos.y = (int) y;
		}
    
		glfwSetWindowSizeCallback(handle, windowResizeCallback);
		glfwSetCursorEnterCallback(handle, windowEnterCallback);
		glfwSetCursorPosCallback(handle, cursorPosCallback);
		glfwSetCharCallback(handle, charCallback);
		glfwSetKeyCallback(handle, keyCallback);
		glfwSetMouseButtonCallback(handle, mouseButtonCallback);
		glfwSetScrollCallback(handle, scrollCallback);

		glfwSetWindowPos(handle, 0, 32);
	}

    /**
    Completely uninitializes a window.  This shuts down all associated renderers and input managers.
    */
    virtual void uninitialize()
	{}

    /**
    Call this when changing resolution without necessarily calling initialize().
    On Windows, resizing a window wouldn't require an initialize call.
    If in full screen or switching to full screen or out of fullscreen, any screen changes require a full reinitializing.
    */
    virtual void resize(int screenWidth, int screenHeight)
	{}

    /**
    Polls the window input events
    */
    virtual void pollEvents()
	{
		glfwPollEvents();
	}

    /**
    Called at the beginning of a frame
    */
    virtual void beginFrame()
	{}

    /**
    Called at the end of a frame 
    */
    virtual void endFrame()
	{
		glfwSwapBuffers(handle);
	}


	
    static void windowResizeCallback(GLFWwindow * window, int width, int height);

    static void charCallback(GLFWwindow * window, unsigned int character);
    static void cursorPosCallback(GLFWwindow * window, double x, double y);
    static void mouseButtonCallback(GLFWwindow * window, int button, int action, int mods);
    static void keyCallback(GLFWwindow * window, int key, int scancode, int action, int mods);
    static void scrollCallback(GLFWwindow * window, double x, double y);
    static void windowEnterCallback(GLFWwindow * window, int didEnter);

    static illInput::InputManager * inputManager;

	GLFWwindow * getHandle()
	{
		return handle;
	}

private:
	
    glm::ivec2 m_lastMousePos;
	GLFWwindow * handle = nullptr;

};
