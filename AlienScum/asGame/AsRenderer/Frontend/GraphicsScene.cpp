#include <cassert>

#include "../../illFrameWork/Math/Iterators/ConvexMeshIterator.h"

#include "GraphicsScene.h"
#include "LightNode.h"

#include "../Backend/RendererBackend.h"

#include "../../illFrameWork/Graphics/Objects/Camera/Camera.h"

namespace illGraphics {

void GraphicsScene::setupFrame() {
    m_rendererBackend->setupFrame();
   
    ++m_frameCounter;
}

void GraphicsScene::render(const illGraphics::Camera& camera) {
    m_renderQueues.m_depthPassObjects = 0;
    m_rendererBackend->setupViewport(camera);

    LOG_DEBUG("RENDERER ABOUT TO RENDER SKYBOX");

    m_rendererBackend->renderSkyBox(camera);

    //get the frustum iterator
    MeshEdgeList<> meshEdgeList = camera.getViewFrustum().getMeshEdgeList();
    MultiConvexMeshIterator<> frustumIterator;
    
    getGridVolume().orderedMeshIteratorForMesh(frustumIterator, &meshEdgeList,
        camera.getViewFrustum().m_nearTipPoint,
        camera.getViewFrustum().m_direction);

    while(!frustumIterator.atEnd()) {
        unsigned int currentCell = getGridVolume().indexForCell(frustumIterator.getCurrentPosition());

        /*if(debugCellSet.find(currentCell) != debugCellSet.end()) {
            LOG_ERROR("Cell %u traversed multiple times", currentCell);
        }

        debugCellSet.insert(currentCell);*/
                
        //check if cell is empty
        if(getSceneNodeCell(currentCell).empty() && getStaticNodeCell(currentCell).size() == 0) {
            frustumIterator.forward();
            continue;
        }
        
        frustumIterator.forward();

        //add all nodes in the cell to the render queues
        {
            auto& currCell = getSceneNodeCell(currentCell);

            for(auto cellIter = currCell.begin(); cellIter != currCell.end(); cellIter++) {
                auto node = *cellIter;

                if(node->addedToRenderQueue(m_renderAccessCounter)) {
                    continue;
                }

                node->render(m_renderQueues);
            }
        }

        {
            auto& currCell = getStaticNodeCell(currentCell);

            for(size_t arrayInd = 0; arrayInd < currCell.size(); arrayInd++) {
                auto node = currCell[arrayInd];

                if(node->addedToRenderQueue(m_renderAccessCounter)) {
                    continue;
                }

                node->render(m_renderQueues);
            }
        }

        //draw objects for the depth pass
        m_rendererBackend->depthPass(m_renderQueues, camera);
    }
    
    LOG_DEBUG("RENDERER ABOUT TO RENDER");

    m_rendererBackend->render(m_renderQueues, camera);

    ++m_renderAccessCounter;

    m_renderQueues.m_depthPassSolidStaticMeshes.clear();
    m_renderQueues.m_solidStaticMeshes.clear();
    m_renderQueues.m_depthPassObjects = 0;
}

void GraphicsScene::getLights(const Box<>& boundingBox, std::set<LightNode*>& destination) const {    
    BoxIterator<> iter = m_interactionGrid.boxIterForWorldBounds(boundingBox);
    
    while(!iter.atEnd()) {
        //static lights
        {
            StaticLightNodeContainer& cell = m_staticLightNodes[m_grid.indexForCell(iter.getCurrentPosition())];

            for(size_t nodeInd = 0; nodeInd < cell.size(); nodeInd++) {
                LightNode * node = cell[nodeInd];
                assert(node->getType() == GraphicsNode::Type::LIGHT);

                if(node->m_accessCounter <= m_accessCounter) {
                    node->m_accessCounter = m_accessCounter + 1;

                    if(boundingBox.intersects(node->getWorldBoundingVolume())) {
                        destination.insert(node);
                    }
                }
            }
        }

        //moveable lights
        {
            LightNodeContainer& cell = m_lightNodes[m_grid.indexForCell(iter.getCurrentPosition())];

            for(auto nodeIter = cell.cbegin(); nodeIter != cell.cbegin(); nodeIter++) {
                LightNode * node = *nodeIter;
                assert(node->getType() == GraphicsNode::Type::LIGHT);

                if(node->m_accessCounter <= m_accessCounter) {
                    node->m_accessCounter = m_accessCounter + 1;

                    if(boundingBox.intersects(node->getWorldBoundingVolume())) {
                        destination.insert(node);
                    }
                }
            }
        }

        iter.forward();
    }

    ++m_accessCounter;
}

void GraphicsScene::addNode(GraphicsNode * node) {
    //regular nodes
    if(node->getType() != GraphicsNode::Type::LIGHT
            || (m_trackLightsInVisibilityGrid && node->getType() == GraphicsNode::Type::LIGHT)) {
        BoxIterator<> iter = m_grid.boxIterForWorldBounds(node->getWorldBoundingVolume());
       
        do {
            m_sceneNodes[m_grid.indexForCell(iter.getCurrentPosition())].insert(node);
        } while(iter.forward());
    }

    //lights
    if(node->getType() == GraphicsNode::Type::LIGHT) {
        BoxIterator<> iter = m_interactionGrid.boxIterForWorldBounds(node->getWorldBoundingVolume());
                
        do {
            m_lightNodes[m_grid.indexForCell(iter.getCurrentPosition())].insert(static_cast<LightNode *>(node));
        } while(iter.forward());
    }
}

void GraphicsScene::removeNode(GraphicsNode * node) {
    //regular nodes
    if(node->getType() != GraphicsNode::Type::LIGHT
            || (m_trackLightsInVisibilityGrid && node->getType() == GraphicsNode::Type::LIGHT)) {
        BoxIterator<> iter = m_grid.boxIterForWorldBounds(node->getWorldBoundingVolume());
            
        do {
            m_sceneNodes[m_grid.indexForCell(iter.getCurrentPosition())].erase(node);
        } while(iter.forward());
    }

    //lights
    if(node->getType() == GraphicsNode::Type::LIGHT) {
        BoxIterator<> iter = m_interactionGrid.boxIterForWorldBounds(node->getWorldBoundingVolume());
                
        do {
            m_lightNodes[m_grid.indexForCell(iter.getCurrentPosition())].erase(static_cast<LightNode *>(node));
        } while(iter.forward());
    }
}

void GraphicsScene::moveNode(GraphicsNode * node, const Box<>& prevBounds) {
    //remove
    {
        //regular nodes
        if(node->getType() != GraphicsNode::Type::LIGHT
                || (m_trackLightsInVisibilityGrid && node->getType() == GraphicsNode::Type::LIGHT)) {
            //TODO: there seems to be an infinite loop in the BoxOmitIterator.  Fix it later.
            //BoxOmitIterator<> iter = m_grid.boxOmitIterForWorldBounds(node->getWorldBoundingVolume(), prevBounds);
            BoxIterator<> iter = m_grid.boxIterForWorldBounds(prevBounds);

            do {
                m_sceneNodes[m_grid.indexForCell(iter.getCurrentPosition())].erase(node);
            } while(iter.forward());
        }

        //lights
        if(node->getType() == GraphicsNode::Type::LIGHT) {
            //BoxOmitIterator<> iter = m_interactionGrid.boxOmitIterForWorldBounds(node->getWorldBoundingVolume(), prevBounds);
            BoxIterator<> iter = m_grid.boxIterForWorldBounds(prevBounds);

            do {
                m_lightNodes[m_grid.indexForCell(iter.getCurrentPosition())].erase(static_cast<LightNode *>(node));
            } while(iter.forward());
        }
    }

    //add
    {
        //regular nodes
        if(node->getType() != GraphicsNode::Type::LIGHT
                || (m_trackLightsInVisibilityGrid && node->getType() == GraphicsNode::Type::LIGHT)) {
            //TODO: there seems to be an infinite loop in the BoxOmitIterator.  Fix it later.
            //BoxOmitIterator<> iter = m_grid.boxOmitIterForWorldBounds(prevBounds, node->getWorldBoundingVolume());
            BoxIterator<> iter = m_grid.boxIterForWorldBounds(node->getWorldBoundingVolume());

            do {
                m_sceneNodes[m_grid.indexForCell(iter.getCurrentPosition())].insert(node);
            } while(iter.forward());
        }

        //lights
        if(node->getType() == GraphicsNode::Type::LIGHT) {
            //BoxOmitIterator<> iter = m_interactionGrid.boxOmitIterForWorldBounds(prevBounds, node->getWorldBoundingVolume());
            BoxIterator<> iter = m_grid.boxIterForWorldBounds(node->getWorldBoundingVolume());

            do {
                m_lightNodes[m_grid.indexForCell(iter.getCurrentPosition())].insert(static_cast<LightNode *>(node));
            } while(iter.forward());
        }
    }
}

}
