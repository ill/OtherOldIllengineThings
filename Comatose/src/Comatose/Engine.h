#ifndef COMA_ENGINE_H_
#define COMA_ENGINE_H_

#include <string>
#include <cstdint>
#include "../illFramework/Util/VoidType.h"

namespace illConsole {
class DeveloperConsole;
}

template<typename T, typename Loader, typename LoadArgs> class ResourceManager;

namespace illGraphics {
class GlfwWindow;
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

namespace illPhysX {
class PhysXApi;

class PhysicsGeometry;
typedef ResourceManager<PhysicsGeometry, PhysXApi, std::string> PhysicsGeometryManager;

class PhysicsMaterial;
typedef ResourceManager<PhysicsMaterial, PhysXApi, std::string> PhysicsMaterialManager;
}

namespace Coma {
struct Engine;

class FixedStepController;

class Theme;
typedef ResourceManager<Theme, Engine, std::string> ThemeManager;

class ObjectDefinition;
typedef ResourceManager<ObjectDefinition, Engine, std::string> ObjectDefinitionManager;

class ObjectData;
typedef ResourceManager<ObjectData, Engine, std::string> ObjectDataManager;

struct Engine {
    //TODO: think of a cleverer way to protect these with getters, or not...  What idiot programmer would ever use these unsafely anyway?  (hint, hint... don't try to change these, just use them)
    //just don't mess with these, do you really want me to go in and write getters when I can just leave them public?
    //I have to set them from main() somehow anyway and I'd have to do PIMPL or make the constructor take them or something.  meh...
    illConsole::DeveloperConsole * m_developerConsole;

    illGraphics::GlfwWindow * m_window;
    illGraphics::GraphicsBackend * m_graphicsBackend;

    illGraphics::MaterialManager * m_materialManager;
    illGraphics::ShaderManager * m_shaderManager;
    illGraphics::ShaderProgramManager * m_shaderProgramManager;
    illGraphics::TextureManager * m_textureManager;
    
    illGraphics::AnimSetManager * m_animSetManager;
    illGraphics::MeshManager * m_meshManager;
    illGraphics::SkeletonManager * m_skeletonManager;
    illGraphics::SkeletonAnimationManager * m_skeletonAnimationManager;

    ThemeManager * m_themeManager;
    ObjectDefinitionManager * m_objectDefinitionManager;
    ObjectDataManager * m_objectDataManager;

    illPhysX::PhysicsGeometryManager * m_physicsGeometryManager;
    illPhysX::PhysicsMaterialManager * m_physicsMaterialManager;

    illInput::InputManager * m_inputManager;

    illPhysX::PhysXApi * m_physXApi;

    FixedStepController * m_gameController;
}; 
}

#endif