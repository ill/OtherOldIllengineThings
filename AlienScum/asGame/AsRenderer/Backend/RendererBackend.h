#ifndef ILL_RENDERER_BACKEND_H_
#define ILL_RENDERER_BACKEND_H_

#include <stdint.h>
#include <unordered_map>

#include "RendererBackend.h"
#include "../Frontend/RenderQueues.h"
#include "../../illFrameWork/Util/Array.h"
#include "../../illFrameWork/Graphics/Objects/Material/ShaderProgram.h"
#include "../../illFrameWork/Graphics/Objects/Material/Texture.h"
#include "../../illFrameWork/Graphics/Objects/Model/Mesh.h"

template<typename T, typename Loader, typename LoadArgs> class ResourceManager;

namespace illGraphics {
class Camera;

class GraphicsBackend;
class GraphicsNode;

class RendererBackend {
public:
    struct DebugBuffer {
        struct Vertex {
            Vertex() {}
            Vertex(const glm::vec3& position, const glm::vec4& color)
                : m_position(position),
                m_color(color)
            {}

            glm::vec3 m_position;
            glm::vec4 m_color;
        };

        struct DebugPoint {
            DebugPoint() {}
            DebugPoint(const Vertex& vertex, glm::mediump_float size)
                : m_vertex(vertex),
                m_size(size)
            {}

            Vertex m_vertex;
            glm::mediump_float m_size;
        };

        struct DebugLine {
            DebugLine() {}
            DebugLine(const Vertex& vertexA, const Vertex& vertexB, glm::mediump_float thickness)
                : m_vertexA(vertexA),
                m_vertexB(vertexB),
                m_thickness(thickness)
            {}
                        
            Vertex m_vertexA;
            Vertex m_vertexB;
            glm::mediump_float m_thickness;
        };
        
        std::vector<DebugPoint> m_points;
        std::vector<DebugLine> m_lines;
    };

    RendererBackend(illGraphics::GraphicsBackend * backend)
        : m_graphicsBackend(backend),
        m_state(State::UNINITIALIZED),
        m_debugLights(false),
        m_debugBounds(false)
    {}

    virtual ~RendererBackend() {}

    enum class State {
        INITIALIZED,
        UNINITIALIZED
    };

    virtual void renderDebugBuffer(const DebugBuffer& debugBuffer, const illGraphics::Camera& camera, bool depthTest = false) {}

    virtual void initialize(illGraphics::ShaderProgramManager * shaderProgramManager);
    virtual void uninitialize();

    inline State getState() const {
        return m_state;
    }

    /**
    Call this before rendering a frame.
    */
    virtual void setupFrame() = 0;

    /**
    Call this before rendering a view.
    */
    virtual void setupViewport(const illGraphics::Camera& camera) = 0;

    //alien scum specific code, refactor this out
    virtual void renderSkyBox(const illGraphics::Camera& camera) = 0;

    /**
    Do a depth pass of objects currently in the depth pass queue in the passed in render queues.
    This should be done per cell after getting an occlusion query for that cell.

    @param renderQueues The render queues object that has all objects to render for the frame.
    @param camera The camera angle to render from.
    @param cellOcclusionQuery The cell occlusion query returned from the occlusionQueryCell() for the cell this is being called for.
        Just pass that in after doing the occlusionQueryCell call.
    */
    virtual void depthPass(illGraphics::RenderQueues& renderQueues, const illGraphics::Camera& camera) = 0;

    /**
    Now the scene is ready to be deferred shaded.
    */
    virtual void render(illGraphics::RenderQueues& renderQueues, const illGraphics::Camera& camera) = 0;
    
    //different debug modes
    //TODO: make a debug version of the renderer separate from the real renderer
    enum class DebugMode {
        NONE,
        
        DEPTH,
        NORMAL,
        DIFFUSE,
        SPECULAR,

        OCCLUDER_DEBUG,

        DIFFUSE_ACCUMULATION,
        SPECULAR_ACCUMULATION
    };

    bool m_debugBounds;
    bool m_debugLights;

    illGraphics::GraphicsBackend * m_graphicsBackend;

    //alien scum specific code to refactor out later
    //just have the skybox rendered this way here
    enum class SkyboxTexture {
        TOP,
        BOTTOM,
        LEFT,
        RIGHT,
        FRONT,
        BACK
    };

    illGraphics::Texture * m_skyBoxTextures[6];

protected:
    State m_state;

    //alien scum specific code to refactor out later
    RefCountPtr<illGraphics::ShaderProgram> m_skyBoxProgram;
    illGraphics::Mesh m_skyBoxMesh;
};

}

#endif
