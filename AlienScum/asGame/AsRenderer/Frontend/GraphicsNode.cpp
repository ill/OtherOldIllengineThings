#include <cassert>

#include "GraphicsNode.h"
#include "GraphicsScene.h"

namespace illGraphics {

void GraphicsNode::move(const glm::vec3& position) {
    Box<> prevBounds(getWorldBoundingVolume());
    m_transform = setTransformPosition(m_transform, position);

    if(m_scene) {
        m_scene->moveNode(this, prevBounds);
    }
}

void GraphicsNode::move(const glm::mat4& transform) {
    Box<> prevBounds(getWorldBoundingVolume());
    m_transform = transform;

    if(m_scene) {
        m_scene->moveNode(this, prevBounds);
    }
}

void GraphicsNode::move(const Box<>& boundingVolume) {
    Box<> prevBounds(getWorldBoundingVolume());
    m_boundingVol = boundingVolume;

    if(m_scene) {
        m_scene->moveNode(this, prevBounds);
    }
}

void GraphicsNode::move(const glm::vec3& position, const Box<>& boundingVolume) {
    Box<> prevBounds(getWorldBoundingVolume());
    m_transform = setTransformPosition(m_transform, position);
    m_boundingVol = boundingVolume;

    if(m_scene) {
        m_scene->moveNode(this, prevBounds);
    }
}

void GraphicsNode::move(const glm::mat4& transform, const Box<>& boundingVolume) {
    Box<> prevBounds(getWorldBoundingVolume());
    m_transform = transform;
    m_boundingVol = boundingVolume;

    if(m_scene) {
        m_scene->moveNode(this, prevBounds);
    }
}

void GraphicsNode::addToScene(GraphicsScene * scene) {
    if(m_scene) {
        removeFromScene();
    }
    m_scene = scene;
    m_scene->addNode(this);
}

void GraphicsNode::removeFromScene() {
    assert(m_scene);
    m_scene->removeNode(this);
}

}