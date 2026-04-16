#include <chrono>
#include <thread>

#include <AntTweakBar.h>

#include "../illFramework/Logging/SerialLogger.h"
#include "../illFramework/Logging/logging.h"
#include "../illFramework/Logging/StdioLogger.h"

#include "../illFramework/Graphics/GlfwWindow.h"
#include "../illFramework/Graphics/API/GlCommon/GlBackend.h"

#include "../illFramework/Input/InputManager.h"
#include "../illFramework/Input/inputEnum.h"

#include "../illFramework/Graphics/Objects/Material/Texture.h"
#include "../illFramework/Graphics/Objects/Material/Shader.h"
#include "../illFramework/Graphics/Objects/Material/ShaderProgram.h"
#include "../illFramework/Graphics/Objects/Material/Material.h"
#include "../illFramework/Graphics/Objects/Model/Mesh.h"

#include "../illFramework/FileSystem/Stdio/StdioFileSystem.h"

illLogging::Logger * illLogging::logger;
illFileSystem::FileSystem * illFileSystem::fileSystem;

int main(int argc, const char ** argv) {
    //init loggers
    illLogging::logger = new illLogging::SerialLogger();    
    illLogging::logger->addLogDestination(new illLogging::StdioLogger());

    LOGGER_BEGIN_CATCH

    //init file system
    illFileSystem::fileSystem = new illFileSystem::StdioFileSystem();

    if(!glfwInit()) {
        LOG_FATAL_ERROR("Failed to initialize GLFW");
    }

    //init window and graphics
    illInput::InputManager * inputManager = new illInput::InputManager();
    illGraphics::GlfwWindow::inputManager = inputManager;
    illGraphics::GlfwWindow * window = new illGraphics::GlfwWindow();    
    illGraphics::GlBackend *graphicsBackend = new illGraphics::GlBackend();

    //init inputs
    inputManager->addPlayer(0);
    inputManager->bindDevice((int) illInput::InputType::PC_KEYBOARD, 0);
    inputManager->bindDevice((int) illInput::InputType::PC_MOUSE, 0);
    inputManager->bindDevice((int) illInput::InputType::PC_MOUSE_BUTTON, 0);
    inputManager->bindDevice((int) illInput::InputType::PC_MOUSE_WHEEL, 0);

    //init tool
    window->setResizeable(true);
    window->initialize();

    TwInit(TW_OPENGL, NULL);

    {
        float timeAccumulator = 0.0f;
        std::chrono::steady_clock::time_point lastLoopTime = std::chrono::steady_clock::now();

        while(true) {
            glfwPollEvents();
            if(glfwWindowShouldClose(window->getGlfwWindow())) {
                break;
            }

            std::chrono::steady_clock::time_point currentLoopTime = std::chrono::steady_clock::now();
            float seconds = (float) (std::chrono::duration_cast<std::chrono::milliseconds>(currentLoopTime - lastLoopTime).count()
                 * std::chrono::milliseconds::period::num) / (float) (std::chrono::milliseconds::period::den);
            lastLoopTime = currentLoopTime;

            /////////////////////
            //draw screen
            window->beginFrame();
            graphicsBackend->beginFrame();
                
            //
            TwDraw();
        
            graphicsBackend->endFrame();
            window->endFrame();

            //force delay 1 ms to avoid precision issues
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    }

    //clean up
    glfwTerminate();
    
    delete graphicsBackend;
    delete window;
    delete inputManager;

    delete illFileSystem::fileSystem;
        
    LOGGER_END_CATCH(illLogging::logger)
        
    delete illLogging::logger;

    return 0;
}