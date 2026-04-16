#ifndef AS_ENGINE_H_
#define AS_ENGINE_H_

#include <string>
#include <cstdint>
#include "../illFramework/Util/VoidType.h"

namespace illConsole {
class DeveloperConsole;
}

template<typename T, typename Loader, typename LoadArgs> class ResourceManager;

namespace illGraphics {
class Window;
class GraphicsBackend;

class Material;
struct MaterialLoader;
typedef ResourceManager<Material, MaterialLoader, std::string> MaterialManager;

class Shader;
struct ShaderLoadArgs;
typedef ResourceManager<Shader, GraphicsBackend, ShaderLoadArgs> ShaderManager;

class ShaderProgram;
struct ShaderProgramLoader;
struct ShaderProgramLoadArgs;
typedef ResourceManager<ShaderProgram, ShaderProgramLoader, ShaderProgramLoadArgs> ShaderProgramManager;

class Texture;
typedef ResourceManager<Texture, GraphicsBackend, std::string> TextureManager;

class AnimSet;
typedef ResourceManager<AnimSet, GraphicsBackend, std::string> AnimSetManager;

class Mesh;
typedef ResourceManager<Mesh, GraphicsBackend, std::string> MeshManager;

class Skeleton;
typedef ResourceManager<Skeleton, GraphicsBackend, std::string> SkeletonManager;

class SkeletonAnimation;
typedef ResourceManager<SkeletonAnimation, GraphicsBackend, std::string> SkeletonAnimationManager;
}

namespace illInput {
class InputManager;
}

namespace asGame {
struct Engine;

class FixedStepController;

struct Engine {
    Engine()
        : m_platformSpecificData(NULL),
          m_developerConsole(NULL),
          m_window(NULL),
          m_graphicsBackend(NULL),
          m_materialManager(NULL),
          m_shaderManager(NULL),
          m_shaderProgramManager(NULL),
          m_textureManager(NULL),
          m_animSetManager(NULL),
          m_meshManager(NULL),
          m_skeletonManager(NULL),
          m_skeletonAnimationManager(NULL),
          m_inputManager(NULL),
          m_gameController(NULL)
    {}

    //TODO: eventually have Engine be a base class
    //have there be a platform specific version of the engine class that does all the platform specific initialization in main
    void * m_platformSpecificData;

    illConsole::DeveloperConsole * m_developerConsole;

    illGraphics::Window * m_window;
    illGraphics::GraphicsBackend * m_graphicsBackend;

    illGraphics::MaterialManager * m_materialManager;
    illGraphics::ShaderManager * m_shaderManager;
    illGraphics::ShaderProgramManager * m_shaderProgramManager;
    illGraphics::TextureManager * m_textureManager;
    
    illGraphics::AnimSetManager * m_animSetManager;
    illGraphics::MeshManager * m_meshManager;
    illGraphics::SkeletonManager * m_skeletonManager;
    illGraphics::SkeletonAnimationManager * m_skeletonAnimationManager;

    illInput::InputManager * m_inputManager;

    FixedStepController * m_gameController;
}; 
}

#endif
