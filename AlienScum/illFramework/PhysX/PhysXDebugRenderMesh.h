#ifndef ILL_PHYSX_DEBUG_RENDER_MESH_H_
#define ILL_PHYSX_DEBUG_RENDER_MESH_H_

#include <PxPhysicsAPI.h>
#include "../Graphics/Objects/Model/Mesh.h"

//TODO: finish this later
namespace illPhysX {
struct PhysXDebugRenderMesh {
    PhysXDebugRenderMesh();

    void update(const physx::PxRenderBuffer& renderBuffer);

    illGraphics::GraphicsBackend * m_graphicsBackend;
    illGraphics::Mesh m_renderDataMesh;
};
}

#endif