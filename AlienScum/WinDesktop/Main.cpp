
#pragma comment(lib, "asGame.lib")
#pragma comment(lib, "illFramework.lib")
#pragma comment(lib, "OpenGL32.lib")
#pragma comment(lib, "glu32.lib")
#pragma comment(lib, "glew32.lib")
#pragma comment(lib, "DevIL.lib")
#pragma comment(lib, "glfw3.lib")

#include <string>
#include <chrono>
#include <thread>
#include <glm/gtc/type_ptr.hpp>

#include "FixedStepController.h"
#include "Game/MainController.h"

#include "Engine.h"

#include "GLFWWindow.h"

#include "../illFramework/Logging/StdioLogger.h"
#include "../illFramework/Logging/SerialLogger.h"
#include "../illFramework/Logging/logging.h"

#include "../illFramework/Console/DeveloperConsole.h"
#include "../illFramework/Console/CommandManager.h"
#include "../illFramework/Console/VariableManager.h"

#include "../illFramework/Input/InputManager.h"
#include "../illFramework/Input/inputEnum.h"

#include "../illFramework/FileSystem/Stdio/StdioFileSystem.h"

#include "../illFramework/Graphics/Window.h"
#include "../illFramework/Graphics/API/GlCommon/GlBackend.h"

#include "../illFramework/Graphics/Objects/Material/Texture.h"
#include "../illFramework/Graphics/Objects/Material/Shader.h"
#include "../illFramework/Graphics/Objects/Material/ShaderProgram.h"
#include "../illFramework/Graphics/Objects/Material/Material.h"
#include "../illFramework/Graphics/Objects/Model/Mesh.h"

/*
initialize the game and all the platform specific components
there's a lot of duplicate code here between the platforms but it's a bit hard to make sure
all the platform specific stuff gets instantiated here

You could also have a class with sets of init functions, then the platform specific versions
of the class that override initializing certain platform specific things,
like initGraphics would set up OpenGL or DirectX depending on the device
*/

asGame::Engine engine;
illLogging::Logger * illLogging::logger;
illFileSystem::FileSystem * illFileSystem::fileSystem;

void startup(int width, int height) {
	//init console
	/*engine.m_developerConsole = new illConsole::DeveloperConsole();
	engine.m_developerConsole->m_variableManager = new illConsole::VariableManager();
	engine.m_developerConsole->m_commandManager = new illConsole::CommandManager();*/

	//init loggers
    illLogging::StdioLogger * stdioLogger = new illLogging::StdioLogger;
    illLogging::logger = new illLogging::SerialLogger();
    illLogging::logger->addLogDestination(stdioLogger);

    LOG_INFO("Initializing engine");

	//init window and graphics
    engine.m_inputManager = new illInput::InputManager();
    engine.m_window = new GLFWWindow(engine.m_inputManager);
    engine.m_graphicsBackend = new illGraphics::GlBackend();

	//init file system
	illFileSystem::fileSystem = new illFileSystem::StdioFileSystem();

	//init inputs
	engine.m_inputManager->addPlayer(0);
	engine.m_inputManager->bindDevice((int) illInput::InputType::MOUSE_MOTION, 0);
	engine.m_inputManager->bindDevice((int) illInput::InputType::MOUSE_BUTTON, 0);

	{
		illInput::InputBinding vertLook((int)illInput::InputType::MOUSE_MOTION, (int)illInput::Axis::AX_Y);
	    engine.m_inputManager->bindAction(0, vertLook, "VerticalLook", illInput::InputManager::ActionType::CONTROL);
		
        illInput::InputBinding horizLook((int)illInput::InputType::MOUSE_MOTION, (int)illInput::Axis::AX_X);
	    engine.m_inputManager->bindAction(0, horizLook, "HorizontalLook", illInput::InputManager::ActionType::CONTROL);

        illInput::InputBinding mouseClick((int)illInput::InputType::MOUSE_BUTTON, (int)GLFW_MOUSE_BUTTON_1);
	    engine.m_inputManager->bindAction(0, mouseClick, "Fire", illInput::InputManager::ActionType::CONTROL);
	}

	//init resource managers
	engine.m_shaderManager = new illGraphics::ShaderManager(engine.m_graphicsBackend);

	illGraphics::ShaderProgramLoader shaderProgramLoader(engine.m_graphicsBackend, engine.m_shaderManager);
	engine.m_shaderProgramManager = new illGraphics::ShaderProgramManager(&shaderProgramLoader);

	engine.m_textureManager = new illGraphics::TextureManager(engine.m_graphicsBackend);

	illGraphics::MaterialLoader materialLoader(engine.m_shaderProgramManager, engine.m_textureManager);
	materialLoader.m_forceForwardRendering = true;      //on mobile, YES!  TODO: just take out deferred shading all together from mobile?
	engine.m_materialManager = new illGraphics::MaterialManager(&materialLoader);

	engine.m_meshManager = new illGraphics::MeshManager(engine.m_graphicsBackend);

	//init game
	engine.m_window->initialize(width, height);

	//temporary hack to wait for the window to init
	//ideally, the app would handle running just fine without the graphics if it had to, such as to handle networking and sound and stuff
	/*while(engine.m_window->getState() != illGraphics::Window::State::WIN_FULL) {
	    LOG_DEBUG("Waiting for the window!");
	    std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}*/

    glfwSetInputMode(static_cast<GLFWWindow *>(engine.m_window)->getHandle(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	LOG_INFO("Engine ready");

	asGame::MainController * mainController = new asGame::MainController(&engine);
	asGame::FixedStepController * loopController = new asGame::FixedStepController(mainController, &engine);
	engine.m_gameController = loopController;

	LOG_INFO("Game ready");
}

void shutDown() {
    LOG_INFO("Tearing down engine");

    //clean up
    delete engine.m_meshManager;
    delete engine.m_materialManager;
    delete engine.m_textureManager;
    delete engine.m_shaderProgramManager;
    delete engine.m_shaderManager;

    delete engine.m_graphicsBackend;
    delete engine.m_window;
    delete engine.m_inputManager;

    delete illFileSystem::fileSystem;

    /*delete engine.m_developerConsole->m_variableManager;
    delete engine.m_developerConsole->m_commandManager;
    delete engine.m_developerConsole;*/

    delete illLogging::logger;
    //TODO: delete androidLogger;

    LOG_INFO("Engine torn down");
}

void update() {
    LOG_DEBUG("Update Window %p Engine %p", engine.m_window, &engine);
	
    engine.m_gameController->update();
    engine.m_gameController->render();
}

int main()
{
	startup(1920, 1080);

	while (! glfwWindowShouldClose(static_cast<GLFWWindow *>(engine.m_window)->getHandle()))
		update();

	system("PAUSE");
	return 0;
}
