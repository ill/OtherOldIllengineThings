
#include "GLFWWindow.h"
#include "InputBinding.h"
#include "../illFramework/Input/InputManager.h"


illInput::InputManager * GLFWWindow::inputManager = nullptr;

void GLFWWindow::windowResizeCallback(GLFWwindow* window, int width, int height) {
    GLFWWindow * illWindow = static_cast<GLFWWindow *>(glfwGetWindowUserPointer(window));

    illWindow->m_screenWidth = width;
    illWindow->m_screenHeight = height;
	illWindow->m_aspectRatio = (float) width / (float) height;
}

void GLFWWindow::charCallback(GLFWwindow * window, unsigned int character) {
}

void GLFWWindow::cursorPosCallback(GLFWwindow * window, double x, double y) {
    GLFWWindow * illWindow = static_cast<GLFWWindow *>(glfwGetWindowUserPointer(window));

    illInput::InputBinding inputBinding;    
    inputBinding.m_deviceType = (int) illInput::InputType::PC_MOUSE;
    
    glm::ivec2 mousePos = glm::ivec2((int) x, (int) y);
    glm::ivec2 relMove = mousePos - illWindow->m_lastMousePos;    

    {
        inputBinding.m_input = (int)illInput::Axis::AX_VAL;
        illInput::MousePosition pos(mousePos);
        inputManager->onValueInput(inputBinding, &pos, sizeof(illInput::MousePosition));
    }

    if(relMove.x != 0) {
        inputBinding.m_input = (int)illInput::Axis::AX_X;
        inputManager->onAnalogInput(inputBinding, (float) relMove.x);

        if(relMove.x > 0) {
            inputBinding.m_input = (int)illInput::Axis::AX_X_POS;
            inputManager->onAnalogInput(inputBinding, (float) relMove.x);
        }

        if(relMove.x < 0) {
            inputBinding.m_input = (int)illInput::Axis::AX_X_NEG;
            inputManager->onAnalogInput(inputBinding, (float) -relMove.x);
        }
    }

    if(relMove.y != 0.0) {
        inputBinding.m_input = (int)illInput::Axis::AX_Y;
        inputManager->onAnalogInput(inputBinding, (float) relMove.y);

        if(relMove.y > 0.0) {
            inputBinding.m_input = (int)illInput::Axis::AX_Y_POS;
            inputManager->onAnalogInput(inputBinding, (float) relMove.y);
        }
    
        if(relMove.y < 0.0) {
            inputBinding.m_input = (int)illInput::Axis::AX_Y_NEG;
            inputManager->onAnalogInput(inputBinding, (float) -relMove.y);
        }
    }

    illWindow->m_lastMousePos = mousePos;
}

void GLFWWindow::mouseButtonCallback(GLFWwindow * window, int button, int action, int mods) {
    illInput::InputBinding inputBinding;
    
    inputBinding.m_deviceType = (int) illInput::InputType::PC_MOUSE_BUTTON;
    inputBinding.m_input = button;
            
    if(action == GLFW_PRESS) {
        inputManager->onPress(inputBinding);
    }
    else if(action == GLFW_RELEASE) {
        inputManager->onRelease(inputBinding);
    }
}

void GLFWWindow::keyCallback(GLFWwindow * window, int key, int scancode, int action, int mods) {
    illInput::InputBinding inputBinding;
    
    inputBinding.m_deviceType = (int) illInput::InputType::PC_KEYBOARD;
    inputBinding.m_input = key;
            
    if(action == GLFW_PRESS) {
        inputManager->onPress(inputBinding);
    }
    else if(action == GLFW_RELEASE) {
        inputManager->onRelease(inputBinding);
    }
}

void GLFWWindow::scrollCallback(GLFWwindow * window, double x, double y) {
    illInput::InputBinding inputBinding;    
    inputBinding.m_deviceType = (int) illInput::InputType::PC_MOUSE_WHEEL;
        
    if(x != 0.0) {
        inputBinding.m_input = (int)illInput::Axis::AX_X;
        inputManager->onAnalogInput(inputBinding, (float) x);
        inputManager->onAnalogInput(inputBinding, 0.0f);

        if(x > 0.0) {
            inputBinding.m_input = (int)illInput::Axis::AX_X_POS;
            inputManager->onAnalogInput(inputBinding, (float) x);
            inputManager->onAnalogInput(inputBinding, 0.0f);
        }

        if(x < 0.0) {
            inputBinding.m_input = (int)illInput::Axis::AX_X_NEG;
            inputManager->onAnalogInput(inputBinding, (float) -x);
            inputManager->onAnalogInput(inputBinding, 0.0f);
        }
    }

    if(y != 0.0) {
        inputBinding.m_input = (int)illInput::Axis::AX_Y;
        inputManager->onAnalogInput(inputBinding, (float) y);
        inputManager->onAnalogInput(inputBinding, 0.0f);

        if(y > 0.0) {
            inputBinding.m_input = (int)illInput::Axis::AX_Y_POS;
            inputManager->onAnalogInput(inputBinding, (float) y);
            inputManager->onAnalogInput(inputBinding, 0.0f);
        }
    
        if(y < 0.0) {
            inputBinding.m_input = (int)illInput::Axis::AX_Y_NEG;
            inputManager->onAnalogInput(inputBinding, (float) -y);
            inputManager->onAnalogInput(inputBinding, 0.0f);
        }
    }
}

void GLFWWindow::windowEnterCallback(GLFWwindow * window, int didEnter) {
    if(didEnter) {
        GLFWWindow * illWindow = static_cast<GLFWWindow *>(glfwGetWindowUserPointer(window));
        double x;
        double y;

        glfwGetCursorPos(window, &x, &y);
        illWindow->m_lastMousePos.x = (int) x;
        illWindow->m_lastMousePos.y = (int) y;
    }
}
