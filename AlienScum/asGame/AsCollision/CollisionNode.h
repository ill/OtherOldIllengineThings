#ifndef ILL_COLLISION_NODE_H_
#define ILL_COLLISION_NODE_H_

#include <unordered_map>
#include "../../illFrameWork/Math/Box.h"

namespace illCollision {

class CollisionScene;

class CollisionNode {
public:
    typedef int Type;

    inline CollisionNode(const glm::mat4& transform, const Box<>& boundingVol, Type type, void * userData = NULL)
        : m_accessCounter(0),
        m_transform(transform),
        m_boundingVol(boundingVol),
        m_scene(NULL),
        m_type(type)
    {}

    virtual ~CollisionNode() {
        if(m_scene) {
            removeFromScene();
        }
    }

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

    void addToScene(CollisionScene * scene);
    void removeFromScene();

    inline CollisionScene * getScene() const {
        return m_scene;
    }
    
    inline Type getType() const {
        return m_type;
    }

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

    CollisionScene * m_scene;

    //type and user data are used to help during collision filtering
    Type m_type;
    void * m_userData;
        
    friend class CollisionScene;
};

//TODO: make these GUIDs?
const CollisionNode::Type COLL_ALL = 0;
const CollisionNode::Type COLL_NONE = -1;

}

#endif
