#ifndef ILL_PHYSICS_CONVEX_MESH_H_
#define ILL_PHYSICS_CONVEX_MESH_H_

#include "../../Util/ResourceBase.h"
#include "../../Util/ResourceManager.h"

#include "../PhysXApi.h"

namespace illPhysX {
class PhysicsConvexMesh : public ResourceBase<PhysXApi> {
public:
    PhysicsConvexMesh()
        : ResourceBase(),
        m_convexMesh(NULL)
    {}

    virtual ~PhysicsConvexMesh() {
        unload();
    }

    virtual void unload();
    virtual void reload(PhysXApi * backend);
    
    void loadInternalForStream(physx::PxInputStream& fileInputStream, PhysXApi * backend);
    //TODO: add method for loading from mesh data and cooking

    inline physx::PxConvexMesh * getConvexMesh() const {
        return m_convexMesh;
    }

private:
    physx::PxConvexMesh * m_convexMesh; 
};

typedef ResourceManager<PhysicsConvexMesh, PhysXApi> PhysicsConvexMeshManager;
}

#endif