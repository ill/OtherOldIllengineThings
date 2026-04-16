#ifndef ILL_GRAPHICS_ENTITY_H_
#define ILL_GRAPHICS_ENTITY_H_

#include <unordered_map>
#include "../../../Math/geomUtil.h"
#include "../../../Math/Box.h"
#include "RenderQueues.h"

namespace illGraphics {

class GraphicsScene;

class GraphicsNode {
public:
    enum class Type {
        MESH,
        SKELETAL_MESH,
        LIGHT
    };

    virtual ~GraphicsNode() {
        if(m_scene) {
            removeFromScene();
        }
    }

    /**
    Invokes the node to add itself to the render queue.  It's up to the node to do this correctly
    and add itself into the right queue.

    @param renderQueues The render queues struct that has all the objects to render queued up.
    */
    virtual void render(RenderQueues& renderQueues) = 0;

    /**
    Gets the world position of the node in the scene.
    */
    inline glm::vec3 getPosition() const {
        return getTransformPosition(m_transform);
    }

    /**
    Gets the world transform of the node in the scene.  Use this for rendering.
    */
    inline const glm::mat4& getTransform() const {
        return m_transform;
    }

    /**
    Gets the local bounding volume around the origin.  This should encompass the entire object as tightly as possible.
    */
    inline const Box<>& getBoundingVolume() const {
        return m_boundingVol;
    }

    /**
    Gets the world bounding volume by just taking the bounding volume and offsetting it by the world position.
    This determines a lot of things like the scene grid cells where the node will be stored, and possibly some
    broadphase collision checks or something.
    */
    inline Box<> getWorldBoundingVolume() const {
        return m_boundingVol + getPosition();
    }

    void move(const glm::vec3& position);
    void move(const glm::mat4& transform);
    void move(const Box<>& boundingVolume);

    void move(const glm::vec3& position, const Box<>& boundingVolume);
    void move(const glm::mat4& transform, const Box<>& boundingVolume);

    void addToScene(GraphicsScene * scene);
    void removeFromScene();

    inline GraphicsScene * getScene() const {
        return m_scene;
    }
    
    inline Type getType() const {
        return m_type;
    }
    
    inline bool addedToRenderQueue(uint64_t renderAccessCounter) const {
        if(m_renderAccessCounter <= renderAccessCounter) {
            m_renderAccessCounter = renderAccessCounter + 1;
            return false;
        }
        else {
            return true;
        }
    }

protected:
    inline GraphicsNode(const glm::mat4& transform, const Box<>& boundingVol, Type type)
        : m_accessCounter(0),
        m_renderAccessCounter(0),
        m_transform(transform),
        m_boundingVol(boundingVol),
        m_scene(NULL),
        m_type(type)
    {}

    /**
    This is so visibility culling queries don't return duplicate results when an object intersects multiple cells.
    */
    mutable uint64_t m_renderAccessCounter;

private:
    /**
    This is so scene queries don't return duplicate results when an object intersects multiple cells.
    */
    uint64_t m_accessCounter;

    glm::mat4 m_transform;

    /**
    The node's local bounding box not relative to the world.
    To find it relative to the world, offset it by the transform position.
    */
    Box<> m_boundingVol;

    GraphicsScene * m_scene;

    Type m_type;
        
    friend class GraphicsScene;
};

}

#endif