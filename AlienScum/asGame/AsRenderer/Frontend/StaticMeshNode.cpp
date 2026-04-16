#include <cassert>
#include "StaticMeshNode.h"
#include "GraphicsScene.h"

namespace illGraphics {

void StaticMeshNode::render(RenderQueues& renderQueues) {
    assert(!m_mesh.isNull());
    
    //place the mesh in the appropriate render queue
    for(uint8_t groupInd = 0; groupInd < m_primitiveGroups.size(); groupInd++) {
        PrimitiveGroupInfo& group = m_primitiveGroups[groupInd];

        assert(!group.m_material.isNull());

        switch(group.m_material->getMaterialProperties()->m_blendMode) {
        case illGraphics::Material::BlendMode::NONE: {
                
                if(m_occluderType == OccluderType::ALWAYS || (m_occluderType == OccluderType::LIMITED && renderQueues.m_depthPassObjects < renderQueues.m_depthPassLimit)) {
                    MeshData<>::PrimitiveGroup& test = m_mesh->getMeshFrontentData()->getPrimitiveGroup(groupInd);

                    auto& list = renderQueues.m_depthPassSolidStaticMeshes[((Material::GenericMaterialProperties *) group.m_material->getMaterialProperties())->m_depthPassProgram.get()][group.m_material.get()][m_mesh.get()];

                    list.emplace_back();
                    list.back().m_node = this;
                    list.back().m_primitiveGroup = groupInd;

                    ++renderQueues.m_depthPassObjects;
                }
                
                {
                    auto& list = renderQueues.m_solidStaticMeshes[((Material::GenericMaterialProperties *) group.m_material->getMaterialProperties())->m_shaderProgram.get()][group.m_material.get()][m_mesh.get()];

                    list.emplace_back();
                    list.back().m_meshInfo.m_node = this;
                    list.back().m_meshInfo.m_primitiveGroup = groupInd;

                    /*if(group.m_material->getForceForwardRendering())*/ {
                        getScene()->getLights(getWorldBoundingVolume(), list.back().m_affectingLights);
                    }
                }
            }
            break;

        case illGraphics::Material::BlendMode::ADDITIVE: {
                auto& list = renderQueues.m_unsolidStaticMeshes[((Material::GenericMaterialProperties *) group.m_material->getMaterialProperties())->m_shaderProgram.get()][group.m_material.get()][m_mesh.get()];

                list.emplace_back();
                list.back().m_meshInfo.m_node = this;
                list.back().m_meshInfo.m_primitiveGroup = groupInd;

                //TODO: when this is used, also store whether or not an occlusion query is needed for the node

                /*if(group.m_material->getForceForwardRendering())*/ {
                    getScene()->getLights(getWorldBoundingVolume(), list.back().m_affectingLights);
                }
            }
            break;

        case illGraphics::Material::BlendMode::ALPHA:
        case illGraphics::Material::BlendMode::PREMULT_ALPHA: {
                //TODO: handle the depth sorted stuff
            }
            break;
        }
    }
}

}
