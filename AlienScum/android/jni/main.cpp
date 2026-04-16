#include <jni.h>
#include <android_native_app_glue.h>
#include <android/sensor.h>
#include <android/log.h>
#include <string>
#include <chrono>
#include <thread>
#include <glm/gtc/type_ptr.hpp>

#include "FixedStepController.h"
#include "Game/MainController.h"

#include "Engine.h"

#include "../illFramework/Android/AndroidLogger.h"
#include "../illFramework/Logging/SerialLogger.h"
#include "../illFramework/Logging/logging.h"

#include "../illFramework/Console/DeveloperConsole.h"
#include "../illFramework/Console/CommandManager.h"
#include "../illFramework/Console/VariableManager.h"

#include "../illFramework/Input/InputManager.h"
#include "../illFramework/Input/inputEnum.h"

#include "../illFramework/FileSystem/Physfs/PhysFsFileSystem.h"

#include "../illFramework/Android/AndroidWindow.h"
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

void startup(int width, int height, const char * apkPath) {
	//init console
	/*engine.m_developerConsole = new illConsole::DeveloperConsole();
	engine.m_developerConsole->m_variableManager = new illConsole::VariableManager();
	engine.m_developerConsole->m_commandManager = new illConsole::CommandManager();*/

	//init loggers
    illAndroid::AndroidLogger * androidLogger = new illAndroid::AndroidLogger;
    illLogging::logger = new illLogging::SerialLogger();
    illLogging::logger->addLogDestination(androidLogger);

    LOG_INFO("Initializing engine");

	//init window and graphics
    engine.m_inputManager = new illInput::InputManager();
    engine.m_window = new illAndroid::AndroidWindow(engine.m_inputManager);
    engine.m_graphicsBackend = new illGraphics::GlBackend();

	//init file system
	illFileSystem::fileSystem = new illFileSystem::PhysFsFileSystem();
	static_cast<illFileSystem::PhysFsFileSystem *>(illFileSystem::fileSystem)->init(NULL);
	illFileSystem::fileSystem->addPath(apkPath);

	//init inputs
	engine.m_inputManager->addPlayer(0);
	engine.m_inputManager->bindDevice((int) illInput::InputType::DEVICE_ORIENTATION, 0);

	{
	    illInput::InputBinding inputBinding;

        inputBinding.m_deviceType = (int) illInput::InputType::DEVICE_ORIENTATION;
        inputBinding.m_input = 0;

	    engine.m_inputManager->bindAction(0, inputBinding, "Look", illInput::InputManager::ActionType::CONTROL);

	    //TODO: bind the rest of the inputs
	}

	{
        illInput::InputBinding inputBinding;

        inputBinding.m_deviceType = (int) illInput::InputType::SCREEN_TOUCH;
        inputBinding.m_input = 0;

        engine.m_inputManager->bindAction(0, inputBinding, "Fire", illInput::InputManager::ActionType::CONTROL);

        //TODO: bind the rest of the inputs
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

extern "C" {
    JNIEXPORT void JNICALL Java_com_hackathon_alienscum_GL2JNILib_init(JNIEnv * env, jobject obj,  jint width, jint height, jstring apkPath);
    JNIEXPORT void JNICALL Java_com_hackathon_alienscum_GL2JNILib_step(JNIEnv * env, jobject obj);

    JNIEXPORT void JNICALL Java_com_hackathon_alienscum_GL2JNILib_onOrientationChange(JNIEnv * env, jobject obj, jfloatArray orientation);

    JNIEXPORT void JNICALL Java_com_hackathon_alienscum_GL2JNILib_onTouchDown(JNIEnv * env, jobject obj, jfloat x, jfloat y);
    JNIEXPORT void JNICALL Java_com_hackathon_alienscum_GL2JNILib_onTouchUp(JNIEnv * env, jobject obj, jfloat x, jfloat y);
};

JNIEXPORT void JNICALL Java_com_hackathon_alienscum_GL2JNILib_init(JNIEnv * env, jobject obj,  jint width, jint height, jstring apkPath)
{
    const char* apkPathCstr = env->GetStringUTFChars(apkPath, NULL);

    startup(width, height, apkPathCstr);
}

JNIEXPORT void JNICALL Java_com_hackathon_alienscum_GL2JNILib_step(JNIEnv * env, jobject obj)
{
    update();
}

JNIEXPORT void JNICALL Java_com_hackathon_alienscum_GL2JNILib_onOrientationChange(JNIEnv * env, jobject obj, jfloatArray orientation)
{
    if (!orientation || !engine.m_window) {
        return;
    }

    jfloat* javaOrientationArr = env->GetFloatArrayElements(orientation, 0);

    /*LOG_DEBUG("Java Orientation T \n0: %f, 1: %f, 2: %f\n 3: %f, 4: %f, 5: %f\n 6: %f, 7: %f, 8: %f",
        javaOrientationArr[0], javaOrientationArr[1], javaOrientationArr[2],
        javaOrientationArr[3], javaOrientationArr[4], javaOrientationArr[5],
        javaOrientationArr[6], javaOrientationArr[7], javaOrientationArr[8]);*/

    glm::mat3 cppOrientationMat = glm::transpose(glm::mat3(glm::rotate(glm::mat4(glm::make_mat3(javaOrientationArr)), 90.0f, 1.0f, 0.f, 0.f)));

    /*LOG_DEBUG("Cpp Orientation T \n0: %f, 1: %f, 2: %f\n 3: %f, 4: %f, 5: %f\n 6: %f, 7: %f, 8: %f",
        cppOrientationMat[0][0], cppOrientationMat[1][0], cppOrientationMat[2][0],
        cppOrientationMat[0][1], cppOrientationMat[1][1], cppOrientationMat[2][1],
        cppOrientationMat[0][2], cppOrientationMat[1][2], cppOrientationMat[2][2]);*/

    env->ReleaseFloatArrayElements(orientation, javaOrientationArr, 0);

    static_cast<illAndroid::AndroidWindow *>(engine.m_window)->setCurrentDeviceOrientaiton(cppOrientationMat);
}

JNIEXPORT void JNICALL Java_com_hackathon_alienscum_GL2JNILib_onTouchDown(JNIEnv * env, jobject obj, jfloat x, jfloat y)
{
    illAndroid::InputEvent event;
    event.m_type = illAndroid::EventType::FINGER_DOWN;
    event.m_fingerDownEvent.m_posX = x;
    event.m_fingerDownEvent.m_posY = y;

    static_cast<illAndroid::AndroidWindow *>(engine.m_window)->pushInputEvent(event);
}

JNIEXPORT void JNICALL Java_com_hackathon_alienscum_GL2JNILib_onTouchUp(JNIEnv * env, jobject obj, jfloat x, jfloat y)
{
    illAndroid::InputEvent event;
    event.m_type = illAndroid::EventType::FINGER_UP;
    event.m_fingerUpEvent.m_posX = x;
    event.m_fingerUpEvent.m_posY = y;

    static_cast<illAndroid::AndroidWindow *>(engine.m_window)->pushInputEvent(event);
}
