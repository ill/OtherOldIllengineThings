#include <jni.h>
#include <android_native_app_glue.h>
#include <android/sensor.h>
#include <android/log.h>
#include <string>
#include <chrono>
#include <thread>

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

illLogging::Logger * illLogging::logger;
illFileSystem::FileSystem * illFileSystem::fileSystem;

extern "C" {

/**
 * Process the next input event.
 */
static int32_t engine_handle_input(struct android_app* app, AInputEvent* event) {
    LOG_DEBUG("Handle Input");

    return 0;
}

/**
 * Process the next main command.
 */
static void engine_handle_cmd(struct android_app* app, int32_t cmd) {
    __android_log_print(ANDROID_LOG_INFO, "illEngine Handle Command", "HANDLE COMMAND %d", cmd);

    asGame::Engine * engine = (asGame::Engine*)app->userData;

    __android_log_print(ANDROID_LOG_INFO, "illEngine Handle Command", "engine %p", engine);

    switch (cmd) {
    /**
     * Command from main thread: the AInputQueue has changed.  Upon processing
     * this command, android_app->inputQueue will be updated to the new queue
     * (or NULL).
     */
    case APP_CMD_INPUT_CHANGED:
        __android_log_print(ANDROID_LOG_DEBUG, "illEngine Handle Command", "INPUT CHANGED %d", cmd);
        break;

    /**
     * Command from main thread: a new ANativeWindow is ready for use.  Upon
     * receiving this command, android_app->window will contain the new window
     * surface.
     */
    case APP_CMD_INIT_WINDOW:
        __android_log_print(ANDROID_LOG_INFO, "illEngine Handle Command", "WINDOW INIT COMMAND %d", cmd);

        //engine->m_window->initialize();
        break;

    /**
     * Command from main thread: the existing ANativeWindow needs to be
     * terminated.  Upon receiving this command, android_app->window still
     * contains the existing window; after calling android_app_exec_cmd
     * it will be set to NULL.
     */
    case APP_CMD_TERM_WINDOW:
        __android_log_print(ANDROID_LOG_INFO, "illEngine Handle Command", "WINDOW TERMINATE COMMAND %d", cmd);

        engine->m_window->uninitialize();
        break;

    /**
     * Command from main thread: the current ANativeWindow has been resized.
     * Please redraw with its new size.
     */
    case APP_CMD_WINDOW_RESIZED:
        __android_log_print(ANDROID_LOG_DEBUG, "illEngine Handle Command", "WINDOW RESIZED %d", cmd);
        break;

    /**
     * Command from main thread: the system needs that the current ANativeWindow
     * be redrawn.  You should redraw the window before handing this to
     * android_app_exec_cmd() in order to avoid transient drawing glitches.
     */
    case APP_CMD_WINDOW_REDRAW_NEEDED:
        __android_log_print(ANDROID_LOG_DEBUG, "illEngine Handle Command", "REDRAW NEEDED %d", cmd);
        break;

    /**
     * Command from main thread: the content area of the window has changed,
     * such as from the soft input window being shown or hidden.  You can
     * find the new content rect in android_app::contentRect.
     */
    case APP_CMD_CONTENT_RECT_CHANGED:
        __android_log_print(ANDROID_LOG_DEBUG, "illEngine Handle Command", "RECT CHANGED %d", cmd);
        break;

    /**
     * Command from main thread: the app's activity window has gained
     * input focus.
     */
    case APP_CMD_GAINED_FOCUS:
        __android_log_print(ANDROID_LOG_INFO, "illEngine Handle Command", "WINDOW GAIN FOCUS COMMAND %d", cmd);

        // When our app gains focus, we start monitoring the accelerometer.
        /*if (engine->accelerometerSensor != NULL) {
            ASensorEventQueue_enableSensor(engine->sensorEventQueue,
                    engine->accelerometerSensor);
            // We'd like to get 60 events per second (in us).
            ASensorEventQueue_setEventRate(engine->sensorEventQueue,
                    engine->accelerometerSensor, (1000L/60)*1000);
        }*/
        break;

    /**
     * Command from main thread: the app's activity window has lost
     * input focus.
     */
    case APP_CMD_LOST_FOCUS:
        __android_log_print(ANDROID_LOG_INFO, "illEngine Handle Command", "WINDOW LOST FOCUS COMMAND %d", cmd);

        // When our app loses focus, we stop monitoring the accelerometer.
        // This is to avoid consuming battery while not being used.
        /*if (engine->accelerometerSensor != NULL) {
            ASensorEventQueue_disableSensor(engine->sensorEventQueue,
                    engine->accelerometerSensor);
        }
        // Also stop animating.
        engine->animating = 0;
        engine_draw_frame(engine);*/
        break;

    /**
     * Command from main thread: the current device configuration has changed.
     */
    case APP_CMD_CONFIG_CHANGED:
        __android_log_print(ANDROID_LOG_DEBUG, "illEngine Handle Command", "CONFIG CHANGED %d", cmd);
        break;

    /**
     * Command from main thread: the system is running low on memory.
     * Try to reduce your memory use.
     */
    case APP_CMD_LOW_MEMORY:
        __android_log_print(ANDROID_LOG_DEBUG, "illEngine Handle Command", "LOW MEM %d", cmd);
        break;

    /**
     * Command from main thread: the app's activity has been started.
     */
    case APP_CMD_START:
        __android_log_print(ANDROID_LOG_DEBUG, "illEngine Handle Command", "START %d", cmd);
        break;

    /**
     * Command from main thread: the app's activity has been resumed.
     */
    case APP_CMD_RESUME:
        __android_log_print(ANDROID_LOG_DEBUG, "illEngine Handle Command", "RESUME %d", cmd);
        break;

    /**
     * Command from main thread: the app should generate a new saved state
     * for itself, to restore from later if needed.  If you have saved state,
     * allocate it with malloc and place it in android_app.savedState with
     * the size in android_app.savedStateSize.  The will be freed for you
     * later.
     */
    case APP_CMD_SAVE_STATE:
        __android_log_print(ANDROID_LOG_DEBUG, "illEngine Handle Command", "SAVE STATE COMMAND %d", cmd);
        break;

    /**
     * Command from main thread: the app's activity has been paused.
     */
    case APP_CMD_PAUSE:
        __android_log_print(ANDROID_LOG_DEBUG, "illEngine Handle Command", "PAUSE %d", cmd);
        break;

    /**
     * Command from main thread: the app's activity has been stopped.
     */
    case APP_CMD_STOP:
        __android_log_print(ANDROID_LOG_DEBUG, "illEngine Handle Command", "STOP %d", cmd);
        break;
    }
}

std::string getApkPath(struct android_app * state) {
    ANativeActivity* activity = state->activity;
    JNIEnv* env=0;

    activity->vm->AttachCurrentThread(&env, NULL);

    jclass clazz = env->GetObjectClass(activity->clazz);
    jmethodID methodID = env->GetMethodID(clazz, "getPackageCodePath", "()Ljava/lang/String;");
    jobject result = env->CallObjectMethod(activity->clazz, methodID);

    jboolean isCopy;
    std::string res = env->GetStringUTFChars((jstring)result, &isCopy);
    LOG_DEBUG("Looked up package code path: %s", res.c_str());

    activity->vm->DetachCurrentThread();

    return res;
}

void android_main(struct android_app * state) {
	asGame::Engine engine;

	// Make sure glue isn't stripped.
    app_dummy();

    state->userData = &engine;
	state->onAppCmd = engine_handle_cmd;
	state->onInputEvent = engine_handle_input;

	engine.m_platformSpecificData = &state;

	// Prepare to monitor accelerometer
	    auto sensorMgr = ASensorManager_getInstance();
	    auto accelerometerSensor = ASensorManager_getDefaultSensor(sensorMgr,
	            ASENSOR_TYPE_ACCELEROMETER);
	    auto sensorEventQueue = ASensorManager_createEventQueue(sensorMgr,
	            state->looper, LOOPER_ID_USER, NULL, NULL);


	//init console
	/*engine.m_developerConsole = new illConsole::DeveloperConsole();
	engine.m_developerConsole->m_variableManager = new illConsole::VariableManager();
	engine.m_developerConsole->m_commandManager = new illConsole::CommandManager();*/

	//init loggers
    illAndroid::AndroidLogger androidLogger;
    illLogging::SerialLogger serialLogger;
    serialLogger.addLogDestination(&androidLogger);
    illLogging::logger = &serialLogger;

	LOGGER_BEGIN_CATCH

	//init window and graphics
    engine.m_inputManager = new illInput::InputManager();
    engine.m_window = new illAndroid::AndroidWindow(engine.m_inputManager, state);
    engine.m_graphicsBackend = new illGraphics::GlBackend();

	//init file system
	illFileSystem::fileSystem = new illFileSystem::PhysFsFileSystem();
	static_cast<illFileSystem::PhysFsFileSystem *>(illFileSystem::fileSystem)->init(NULL);
	illFileSystem::fileSystem->addPath(getApkPath(state).c_str());

	//init inputs
	engine.m_inputManager->addPlayer(0);
	/*engine.m_inputManager->bindDevice((int) illInput::InputType::PC_KEYBOARD, 0);
	engine.m_inputManager->bindDevice((int) illInput::InputType::PC_MOUSE, 0);
	engine.m_inputManager->bindDevice((int) illInput::InputType::PC_MOUSE_BUTTON, 0);
	engine.m_inputManager->bindDevice((int) illInput::InputType::PC_MOUSE_WHEEL, 0);*/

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
	//engine.m_window->initialize();

	//temporary hack to wait for the window to init
	//ideally, the app would handle running just fine without the graphics if it had to, such as to handle networking and sound and stuff
	while(engine.m_window->getState() != illGraphics::Window::State::WIN_FULL) {
	    LOG_DEBUG("Waiting for the window!");
	    std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}

	asGame::MainController mainController(&engine);
	asGame::FixedStepController loopController(&mainController, &engine);
	engine.m_gameController = &loopController;

	LOG_DEBUG("Engine ready");

	//main loop, GO!!!!
	loopController.appLoop();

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

	LOGGER_END_CATCH(&serialLogger)

	/*delete engine.m_developerConsole->m_variableManager;
	delete engine.m_developerConsole->m_commandManager;
	delete engine.m_developerConsole;*/

	//delete illLogging::logger;
}

}
