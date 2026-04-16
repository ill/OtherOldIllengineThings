#ifndef ILL_PHYSICS_TRIANGLE_MESH_H_
#define ILL_PHYSICS_TRIANGLE_MESH_H_

#include "../../Util/ResourceBase.h"
#include "../../Util/ResourceManager.h"

#include "../PhysXApi.h"

namespace illPhysX {
class PhysicsTriangleMesh : public ResourceBase<PhysXApi> {
public:
    PhysicsTriangleMesh()
        : ResourceBase(),
        m_triangleMesh(NULL)
    {}

    virtual ~PhysicsTriangleMesh() {
        unload();
    }

    virtual void unload();
    virtual void reload(PhysXApi * backend);
    
    void loadInternalForStream(physx::PxInputStream& fileInputStream, PhysXApi * backend);
    //TODO: add method for loading from mesh data and cooking

    inline physx::PxTriangleMesh * getTriangleMesh() const {
        return m_triangleMesh;
    }

private:
    physx::PxTriangleMesh * m_triangleMesh; 
};

typedef ResourceManager<PhysicsTriangleMesh, PhysXApi> PhysicsTriangleMeshManager;
}

#endif