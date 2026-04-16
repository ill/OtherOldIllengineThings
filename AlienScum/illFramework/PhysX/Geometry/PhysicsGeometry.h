#ifndef ILL_PHYSICS_GEOMETRY_H_
#define ILL_PHYSICS_GEOMETRY_H_

#include <unordered_map>

#include "../../Util/Array.h"
#include "../../Util/ResourceBase.h"
#include "../../Util/ResourceManager.h"

#include "../PhysXApi.h"

#include "PhysicsTriangleMesh.h"
#include "PhysicsConvexMesh.h"

/**
Describes the base geometry template that would be created for a 3D graphics mesh.
It can be used for static meshes as well as animated meshes by describing shape transforms relative to bones.
Contains no info about materials.
*/
namespace illPhysX {
class PhysicsGeometry : public ResourceBase<PhysXApi> {
public:
    struct GeometryTransform {
        physx::PxGeometry * m_geometry;
        physx::PxVec3 m_offset;
        physx::PxQuat m_rotation;
        physx::PxGroupsMask m_collisionMask;
    };

    PhysicsGeometry()
        : ResourceBase()
    {}

    virtual ~PhysicsGeometry() {
        unload();
    }

    virtual void unload();
    virtual void reload(PhysXApi * backend);
    
    const std::unordered_map<size_t, Array<GeometryTransform>>& getBoneToGeometry() const {
        return m_boneToGeometry;
    }

private:
    Array<illPhysX::PhysicsConvexMesh> m_convexMeshes;
    Array<illPhysX::PhysicsTriangleMesh> m_triangleMeshes;    
    std::unordered_map<size_t, Array<GeometryTransform>> m_boneToGeometry; 
};

typedef ResourceManager<PhysicsGeometry, PhysXApi> PhysicsGeometryManager;
}

#endif