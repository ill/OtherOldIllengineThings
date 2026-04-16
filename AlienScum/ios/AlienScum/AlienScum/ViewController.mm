//
//  ViewController.m
//  AlienScum
//
//  Created by Ilya Seletsky on 7/29/14.
//  Copyright (c) 2014 hackathon. All rights reserved.
//

#import "ViewController.h"



#include "FixedStepController.h"
#include "Game/MainController.h"

#include "Engine.h"

#include "../illFramework/iOs/IOsLogger.h"
#include "../illFramework/Logging/SerialLogger.h"
#include "../illFramework/Logging/logging.h"

#include "../illFramework/Console/DeveloperConsole.h"
#include "../illFramework/Console/CommandManager.h"
#include "../illFramework/Console/VariableManager.h"

#include "../illFramework/Input/InputManager.h"
#include "../illFramework/Input/inputEnum.h"

#include "../illFramework/FileSystem/Stdio/StdioFileSystem.h"

#include "../illFramework/iOs/IOsWindow.h"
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



@interface ViewController () {
}
@property (strong, nonatomic) EAGLContext *context;

- (void)setupEngine;
- (void)tearDownEngine;
@end

@implementation ViewController

- (void)viewDidLoad
{
    [super viewDidLoad];
    
    self.context = [[EAGLContext alloc] initWithAPI:kEAGLRenderingAPIOpenGLES2];

    if (!self.context) {
        NSLog(@"Failed to create ES context");
    }
    
    GLKView *view = (GLKView *)self.view;
    view.context = self.context;
    view.drawableDepthFormat = GLKViewDrawableDepthFormat24;
    
    [self setupEngine];
}

- (void)dealloc
{    
    [self tearDownEngine];
    
    if ([EAGLContext currentContext] == self.context) {
        [EAGLContext setCurrentContext:nil];
    }
}

- (void)didReceiveMemoryWarning
{
    [super didReceiveMemoryWarning];

    if ([self isViewLoaded] && ([[self view] window] == nil)) {
        self.view = nil;
        
        [self tearDownEngine];
        
        if ([EAGLContext currentContext] == self.context) {
            [EAGLContext setCurrentContext:nil];
        }
        self.context = nil;
    }

    // Dispose of any resources that can be recreated.
}

- (void)setupEngine
{
    [EAGLContext setCurrentContext:self.context];
    
    //init console
	/*engine.m_developerConsole = new illConsole::DeveloperConsole();
     engine.m_developerConsole->m_variableManager = new illConsole::VariableManager();
     engine.m_developerConsole->m_commandManager = new illConsole::CommandManager();*/
    
	//init loggers
    illIOs::IOsLogger * iosLogger = new illIOs::IOsLogger;
    illLogging::logger = new illLogging::SerialLogger();
    illLogging::logger->addLogDestination(iosLogger);
    
    LOG_INFO("Initializing engine");
    
	//init window and graphics
    engine.m_inputManager = new illInput::InputManager();
    engine.m_window = new illIOs::IOsWindow(engine.m_inputManager);
    engine.m_graphicsBackend = new illGraphics::GlBackend();
    
	//init file system
	illFileSystem::fileSystem = new illFileSystem::StdioFileSystem();
    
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
	engine.m_window->initialize(0, 0);
    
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

- (void)tearDownEngine
{
    [EAGLContext setCurrentContext:self.context];
}

#pragma mark - GLKView and GLKViewController delegate methods

- (void)update
{
    engine.m_gameController->update();
}

- (void)glkView:(GLKView *)view drawInRect:(CGRect)rect
{
    glm::uvec2 currRes = engine.m_window->getResolution();
    
    if(currRes.x != (unsigned int)view.drawableWidth
        || currRes.y != (unsigned int)view.drawableHeight) {
        engine.m_window->resize((unsigned int)view.drawableWidth, (unsigned int)view.drawableHeight);
    }
    
    engine.m_gameController->render();
}

@end
