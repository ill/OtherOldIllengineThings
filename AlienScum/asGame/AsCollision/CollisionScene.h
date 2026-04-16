#ifndef ILL_COLLISION_SCENE_H_
#define ILL_COLLISION_SCENE_H_

#include <stdint.h>
#include <set>
#include <unordered_set>
#include <functional>

#include "../../illFrameWork/Util/Array.h"
#include "../../illFrameWork/Math/GridVolume3D.h"
#include "../../illFrameWork/Math/Sphere.h"
#include "../../illFrameWork/Math/MeshEdgeList.h"
#include "../../illFrameWork/Math/Iterators/BoxIterator.h"
#include "../../illFrameWork/Math/Iterators/BoxOmitIterator.h"
#include "CollisionNode.h"

#include "../../illFrameWork/Logging/logging.h"

#include "CollisionNode.h"

namespace illCollision {
/**
Since I'm not using Nvidia PhysX here, just create a very simple collision querying scene for collision detection.
This is heavily based off the graphics scene and has some duplicate code, making me think I might want to refactor this some time.
The lights interaction grid in the graphics scene is doing pretty much exactly this as well.
*/
class CollisionScene {
public:
    typedef std::unordered_set<CollisionNode*> NodeContainer;
    typedef Array<CollisionNode*> StaticNodeContainer;
    typedef std::function<bool (void*)> CollisionFilteringFunc;
    
    /**
    Creates the scene and its 3D uniform grid.

    @param cellDimensions The dimensions of the grid cells in world units.
    @param cellNumber The number of cells in each dimension.
    */
    inline CollisionScene(const glm::vec3& cellDimensions, const glm::uvec3& cellNumber)
        : m_accessCounter(0),
        m_grid(cellDimensions, cellNumber)
    {
        size_t numCells = cellNumber.x * cellNumber.y * cellNumber.z;

        m_sceneNodes = new NodeContainer[numCells];
        //LOG_DEBUG("Allocated %u Scene Node Cells. Each cell is %u bytes. Allocated %u bytes, %f megabytes.", numCells, sizeof(NodeContainer), numCells * sizeof(NodeContainer), (float) numCells * sizeof(NodeContainer) / 1024.0f / 1024.0f);

        m_staticSceneNodes = new StaticNodeContainer[numCells];
        //LOG_DEBUG("Allocated %u Static Scene Node Cells. Each cell is %u bytes. Allocated %u bytes, %f megabytes.", numCells, sizeof(StaticNodeContainer), numCells * sizeof(StaticNodeContainer), (float) numCells * sizeof(NodeContainer) / 1024.0f / 1024.0f);
    }

    inline ~CollisionScene() {
        delete[] m_sceneNodes;
        delete[] m_staticSceneNodes;
    }
    
    /**
    Returns the grid volume that is used to manage visibility in the scene.
    */
    const GridVolume3D<>& getGridVolume() const {
        return m_grid;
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
    Gets nodes within a bounding volume by querying the collision grid.

    @param boundingVolume The bounding volume to get intersections.
    @param destination The destination set of where to write the intersections.
    */
    void getNodes(const MeshEdgeList<>& boundingVolume, std::set<CollisionNode *>& destination,
        CollisionNode::Type nodeType = COLL_ALL, CollisionFilteringFunc collisionFilteringFunc = [](void * userData) {return true;}) const;

    struct LineCollisionData {
        CollisionNode * m_collisionNode;
        glm::vec3 m_intersectionIn;
        glm::vec3 m_intersectionInNormal;
        glm::vec3 m_intersectionOut;
        glm::vec3 m_intersectionOutNormal;
    };

    /**
    Gets nodes along a line by querying the collision grid in the order they appear on the grid
    */
    void getNodes(const glm::vec3& start, const glm::vec3& end, std::set<LineCollisionData>& destination, int maxObjects = 1,
        CollisionNode::Type nodeType = COLL_ALL, CollisionFilteringFunc collisionFilteringFunc = [](void * userData) {return true;}) const;

private:
    /**
    */
    void addNode(CollisionNode * node);

    /**
    */
    void removeNode(CollisionNode * node);

    /**
    */
    void moveNode(CollisionNode * node, const Box<>& prevBounds);

    /**
    The counter that keeps track of which nodes have been accessed in some way during some call.
    This is to handle nodes that overlap multiple cells in the grid and keeps them from being processed more than once.
    */
    mutable uint64_t m_accessCounter;

    /**
    The 3D uniform grid for the scene.
    This grid is more sparce and is used for the visibility computation.
    */
    GridVolume3D<> m_grid;

    /**
    The scene nodes for each cell managed by the main visibility grid.
    */
    NodeContainer * m_sceneNodes;

    /**
    The static scene nodes for each cell managed by the main visibility grid.
    */
    StaticNodeContainer * m_staticSceneNodes;

    friend class CollisionNode;
};

}

#endif
