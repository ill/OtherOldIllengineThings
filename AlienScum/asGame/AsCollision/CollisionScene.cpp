#include <cassert>

#include "../../illFrameWork/Math/Iterators/ConvexMeshIterator.h"

#include "CollisionScene.h"
#include "CollisionNode.h"

namespace illCollision {

void CollisionScene::addNode(CollisionNode * node) {
    BoxIterator<> iter = m_grid.boxIterForWorldBounds(node->getWorldBoundingVolume());

    do {
        m_sceneNodes[m_grid.indexForCell(iter.getCurrentPosition())].insert(node);
    } while(iter.forward());
}

void CollisionScene::removeNode(CollisionNode * node) {
    BoxIterator<> iter = m_grid.boxIterForWorldBounds(node->getWorldBoundingVolume());

    do {
        m_sceneNodes[m_grid.indexForCell(iter.getCurrentPosition())].erase(node);
    } while(iter.forward());
}

void CollisionScene::moveNode(CollisionNode * node, const Box<>& prevBounds) {
    //remove
    {
        //BoxOmitIterator<> iter = m_grid.boxOmitIterForWorldBounds(node->getWorldBoundingVolume(), prevBounds);
        BoxIterator<> iter = m_grid.boxIterForWorldBounds(node->getWorldBoundingVolume());

        do {
            m_sceneNodes[m_grid.indexForCell(iter.getCurrentPosition())].erase(node);
        } while(iter.forward());
    }

    //add
    {
        //TODO: there seems to be an infinite loop in the BoxOmitIterator.  Fix it later.
        //BoxOmitIterator<> iter = m_grid.boxOmitIterForWorldBounds(prevBounds, node->getWorldBoundingVolume());
        BoxIterator<> iter = m_grid.boxIterForWorldBounds(prevBounds);

        do {
            m_sceneNodes[m_grid.indexForCell(iter.getCurrentPosition())].insert(node);
        } while(iter.forward());
    }
}

void CollisionScene::getNodes(const MeshEdgeList<>& boundingVolume, std::set<CollisionNode*>& destination,
    CollisionNode::Type nodeType, CollisionFilteringFunc collisionFilteringFunc) const {
    //TODO: implement
}

void CollisionScene::getNodes(const glm::vec3& start, const glm::vec3& end, std::set<LineCollisionData>& destination, int maxObjects,
    CollisionNode::Type nodeType, CollisionFilteringFunc collisionFilteringFunc) const {
    //TODO: implement
}

}
