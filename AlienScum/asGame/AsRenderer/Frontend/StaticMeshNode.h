#ifndef ILL_STATIC_MESH_NODE_H_
#define ILL_STATIC_MESH_NODE_H_

#include "GraphicsNode.h"
#include "../../illFrameWork/Util/RefCountPtr.h"
#include "../../illFrameWork/Graphics/Objects/Model/Mesh.h"
#include "../../illFrameWork/Graphics/Objects/Material/Material.h"

namespace illGraphics {

class StaticMeshNode : public GraphicsNode {
public:
    enum class OccluderType {
        ALWAYS,
        LIMITED,
        NEVER
    };

    inline StaticMeshNode(const glm::mat4& transform, const Box<>& boundingVol,
            OccluderType occluderType = OccluderType::ALWAYS)
        : GraphicsNode(transform, boundingVol, Type::MESH),
        m_meshId(-1),
        m_occluderType(occluderType)
    {}

    virtual ~StaticMeshNode() {}

    virtual void render(RenderQueues& renderQueues);

    inline void load(illGraphics::MeshManager * meshManager, illGraphics::MaterialManager * materialManager) {
        if(m_mesh.isNull()) {
            m_mesh = meshManager->getResource(m_meshId);
        }
        
        for(auto iter = m_primitiveGroups.begin(); iter != m_primitiveGroups.end(); iter++) {
            PrimitiveGroupInfo& groupInfo = *iter;

            if(groupInfo.m_visible && groupInfo.m_material.isNull()) {
                groupInfo.m_material = materialManager->getResource(groupInfo.m_materialId);
            }
        }
    }

    inline void unload() {
        m_mesh.reset();

        for(auto iter = m_primitiveGroups.begin(); iter != m_primitiveGroups.end(); iter++) {
            iter->m_material.reset();
        }
    }
        
    size_t m_meshId;
    RefCountPtr<illGraphics::Mesh> m_mesh;

    struct PrimitiveGroupInfo {
        PrimitiveGroupInfo()
            : m_materialId(-1), 
            m_visible(false)
        {}

        size_t m_materialId;
        RefCountPtr<illGraphics::Material> m_material;
        bool m_visible;
    };

    OccluderType m_occluderType;
    std::vector<PrimitiveGroupInfo> m_primitiveGroups;
};

}

#endif
