#ifndef ILL_GRAPHICS_SCENE_H_
#define ILL_GRAPHICS_SCENE_H_

#ifndef ILL_GRAPHICS_SCENE_H_
#define ILL_GRAPHICS_SCENE_H_

#include <stdint.h>
#include <set>
#include <unordered_set>

#include "../../../Util/Array.h"
#include "../../../Math/GridVolume3D.h"
#include "../../../Math/Sphere.h"
#include "../../../Math/Iterators/BoxIterator.h"
#include "../../../Math/Iterators/BoxOmitIterator.h"
#include "GraphicsNode.h"

#include "../../../Logging/logging.h"

template<typename T, typename Loader, typename LoadArgs> class ResourceManager;

namespace illGraphics {
class Camera;
class GraphicsBackend;
struct LightBase;

class Mesh;
typedef ResourceManager<Mesh, GraphicsBackend, std::string> MeshManager;

class Material;
struct MaterialLoader;
typedef ResourceManager<Material, MaterialLoader, std::string> MaterialManager;

class RendererBackend;
class LightNode;

/**
The base graphics scene.
More docs to come.
*/
class GraphicsScene {
public:
    typedef std::unordered_set<GraphicsNode*> NodeContainer;
    typedef Array<GraphicsNode*> StaticNodeContainer;

    typedef std::unordered_set<LightNode*> LightNodeContainer;
    typedef Array<LightNode*> StaticLightNodeContainer;
    
    /**
    Creates the scene and its 3D uniform grid.

    @param cellDimensions The dimensions of the grid cells in world units.
    @param cellNumber The number of cells in each dimension.
    */
    inline GraphicsScene(RendererBackend * rendererBackend,
            illGraphics::MeshManager * meshManager, illGraphics::MaterialManager * materialManager,
            const glm::vec3& cellDimensions, const glm::uvec3& cellNumber,
            const glm::vec3& interactionCellDimensions, const glm::uvec3& interactionCellNumber)
        : m_meshManager(meshManager),
        m_materialManager(materialManager),
        m_rendererBackend(rendererBackend),
        m_accessCounter(0),
        m_renderAccessCounter(0),
        m_grid(cellDimensions, cellNumber),
        m_interactionGrid(interactionCellDimensions, interactionCellNumber),
        m_frameCounter(30),
        m_maxQueries(3000),
        m_returnViewportId(0),
        m_queryVisibilityDuration(30),
        m_queryInvisibilityDuration(4),
        m_queryVisibilityDurationGrowth(2),
        m_queryInvisibilityDurationGrowth(1),
        m_numFramesOverflowed(0)
    {
        size_t numCells = cellNumber.x * cellNumber.y * cellNumber.z;
        size_t numInteractionCells = interactionCellNumber.x * interactionCellNumber.y * interactionCellNumber.z;

        m_sceneNodes = new NodeContainer[numCells];
        //LOG_DEBUG("Allocated %u Scene Node Cells. Each cell is %u bytes. Allocated %u bytes, %f megabytes.", numCells, sizeof(NodeContainer), numCells * sizeof(NodeContainer), (float) numCells * sizeof(NodeContainer) / 1024.0f / 1024.0f);

        m_staticSceneNodes = new StaticNodeContainer[numCells];
        //LOG_DEBUG("Allocated %u Static Scene Node Cells. Each cell is %u bytes. Allocated %u bytes, %f megabytes.", numCells, sizeof(StaticNodeContainer), numCells * sizeof(StaticNodeContainer), (float) numCells * sizeof(NodeContainer) / 1024.0f / 1024.0f);

        m_lightNodes = new LightNodeContainer[numInteractionCells];
        //LOG_DEBUG("Allocated %u Light Node Cells. Each cell is %u bytes. Allocated %u bytes, %f megabytes.", numInteractionCells, sizeof(LightNodeContainer), numInteractionCells * sizeof(LightNodeContainer), (float) numInteractionCells * sizeof(LightNodeContainer) / 1024.0f / 1024.0f);

        m_staticLightNodes = new StaticLightNodeContainer[numInteractionCells];
        //LOG_DEBUG("Allocated %u Static Light Cells. Each cell is %u bytes. Allocated %u bytes, %f megabytes.", numInteractionCells, sizeof(StaticLightNodeContainer), numInteractionCells * sizeof(StaticLightNodeContainer), (float) numInteractionCells * sizeof(StaticLightNodeContainer) / 1024.0f / 1024.0f);

        //LOG_DEBUG("Scene cells take %u bytes, %f megabytes", (numCells * sizeof(NodeContainer) + numCells * sizeof(StaticNodeContainer) + numInteractionCells * sizeof(LightNodeContainer) + numInteractionCells * sizeof(StaticLightNodeContainer)),
        //    (float) (numCells * sizeof(NodeContainer) + numCells * sizeof(StaticNodeContainer) + numInteractionCells * sizeof(LightNodeContainer) + numInteractionCells * sizeof(StaticLightNodeContainer)) / 1024.0f / 1024.0f);

        m_renderQueues.m_depthPassLimit = 75;
    }

    inline ~GraphicsScene() {
        delete[] m_sceneNodes;
        delete[] m_staticSceneNodes;
        delete[] m_lightNodes;
        delete[] m_staticLightNodes;
    }
    
    /**
    Call this each frame before making any render calls to prepare the scene for rendering the next frame.
    */
    void setupFrame();

    /**
    Render a scene from a camera angle.  This interacts with the renderer backend directly.
    @param camera The camera angle to render from.
    @param viewport The viewport number.  Renderers that use occlusion queries need to 
        know which viewport number you are using.
        TODO: might redesign this later since this argument isn't needed in other cases
    */
    void render(const illGraphics::Camera& camera, size_t viewport);

    /**
    For every main viewport you will use, you must register it first.
    This is so the scene can keep track of occlusion queries per viewport.

    If you have just one viewport just call this once.
    If you multiplayer split screen or something, call this for every viewport you will use.

    This will return to you a new viewport id and will allocate
    memory to hold data about occlusion queries.
    */
    size_t registerViewport();

    /**
    When no longer using a viewport, free it.
    */
    void freeViewport(size_t viewport);

    /**
    Returns the grid volume that is used to manage visibility in the scene.
    */
    const GridVolume3D<>& getGridVolume() const {
        return m_grid;
    }

    /**
    Returns the finer grid volume for assisting with spatial queries between objects.
    */
    const GridVolume3D<>& getInteractionGridVolume() const {
        return m_interactionGrid;
    }

    /**
    Returns a reference to the collection of scene nodes at a given cell array index in the visibility culling grid.
    If you have a cell grid index (a 3 element vector) you can call getGridVolume to help convert that into an array index.
    */
    const NodeContainer& getSceneNodeCell(size_t cellArrayIndex) const {
        return m_sceneNodes[cellArrayIndex];
    }

    /**
    Returns a reference to the collection of static scene nodes at a given cell array index in the visibility culling grid.
    If you have a cell grid index (a 3 element vector) you can call getGridVolume to help convert that into an array index.
    */
    const StaticNodeContainer& getStaticNodeCell(size_t cellArrayIndex) const {
        return m_staticSceneNodes[cellArrayIndex];
    }

    /**
    Returns a reference to the collection of light nodes at a given cell array index in the interaction grid.
    If you have a cell grid index (a 3 element vector) you can call getInteractionGridVolume to help convert that into an array index.
    */
    const LightNodeContainer& getLightCell(size_t cellArrayIndex) const {
        return m_lightNodes[cellArrayIndex];
    }

    /**
    Returns a reference to the collection of static light nodes at a given cell array index in the interaction grid.
    If you have a cell grid index (a 3 element vector) you can call getInteractionGridVolume to help convert that into an array index.
    */
    const StaticLightNodeContainer& getStaticLightCell(size_t cellArrayIndex) const {
        return m_staticLightNodes[cellArrayIndex];
    }

    /**
    Gets lights within a bounding box by querying the lights interaction grid.

    @param boundingBox The bounding box to get intersections.
    @param destination The destination set of where to write the intersections.
    */
    void getLights(const Box<>& boundingBox, std::set<LightNode*>& destination) const;
    
private:
    /**
    If true tracks lights in both the lights grid and the main scene grid.
    If false, tracks lights only in the lights grid.

    Forward rendering should leave this as false, and deferred shading should leave this as true.
    */
    bool m_trackLightsInVisibilityGrid;

    /**
    */
    void addNode(GraphicsNode * node);

    /**
    */
    void removeNode(GraphicsNode * node);

    /**
    */
    void moveNode(GraphicsNode * node, const Box<>& prevBounds);

    uint64_t m_frameCounter;

    uint64_t m_maxQueries;
    uint64_t m_queryVisibilityDuration;
    uint64_t m_queryInvisibilityDuration;
    uint64_t m_queryVisibilityDurationGrowth;
    uint64_t m_queryInvisibilityDurationGrowth;
    size_t m_numFramesOverflowed;

    size_t m_returnViewportId;  //the next viewport id that will be returned
    std::unordered_map<size_t, Array<uint64_t>> m_queryFrames;

    RenderQueues m_renderQueues;

    RendererBackend * m_rendererBackend;

    illGraphics::MeshManager * m_meshManager;
    illGraphics::MaterialManager * m_materialManager;

    /**
    The counter that keeps track of which nodes have been accessed in some way during some call.
    This is to handle nodes that overlap multiple cells in the grid and keeps them from being processed more than once.
    */
    mutable uint64_t m_accessCounter;

    /**
    The counter works like accessCounter but works on visibility queries.
    */
    mutable uint64_t m_renderAccessCounter;
    
    /**
    The 3D uniform grid for the scene.
    This grid is more sparce and is used for the visibility computation.
    */
    GridVolume3D<> m_grid;

    /**
    An additional finer grid for keeping track of interactions with other objects.
    This would speed up spatial queries to find all surrounding lights for example.
    */
    GridVolume3D<> m_interactionGrid;

    /**
    The scene nodes for each cell managed by the main visibility grid.
    */
    NodeContainer * m_sceneNodes;

    /**
    The static scene nodes for each cell managed by the main visibility grid.
    */
    StaticNodeContainer * m_staticSceneNodes;

    /**
    The light nodes for each cell managed by the interaction grid.

    Lights are also kept track of in the scene cells structure as well if trackLightsInMain is true.
    */
    LightNodeContainer * m_lightNodes;

    /**
    The static light nodes for each cell managed by the interaction grid.

    Lights are also kept track of in the static scene cells structure as well if trackLightsInMain is true.
    */
    StaticLightNodeContainer * m_staticLightNodes;

    friend class GraphicsNode;
};

}

#endif

#endif
