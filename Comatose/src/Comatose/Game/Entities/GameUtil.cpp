#include "GameUtil.h"

#include "../../../illFramework/Logging/logging.h"

#include "../../../illFramework/PhysX/physXUtil.h"
#include "../../../illFramework/Math/geomUtil.h"

namespace Coma {
physx::PxRigidStatic * createStaticActor(illPhysX::PhysXApi * physXApi, illPhysX::PhysicsGeometry * physicsGeometry, const glm::mat4& transform) {
    glm::vec3 pos = getTransformPosition(transform);

    glm::vec3 scale;
    glm::quat rot;

    getTransformRotationScale(transform, rot, scale);
    
    physx::PxRigidStatic * actor = physXApi->getPhysics()->createRigidStatic(physx::PxTransform(glmToPx(pos), glmToPx(rot)));
    
    //get all bone 0 geometries
    auto& boneToGeometry = physicsGeometry->getBoneToGeometry();
    
    if(boneToGeometry.empty()) {
        LOG_ERROR("Physics Geometry passed into createStaticActor() has no geometry data.");
    }

    if(boneToGeometry.size() > 1) {
        LOG_ERROR("Physics Geometry passed into createStaticActor() has data for more than 1 bone.  This geometry may not be meant for static actors.");
    }

    auto& bone0iter = boneToGeometry.find(0);

    if(bone0iter == boneToGeometry.end()) {
        LOG_ERROR("Physics Geometry passed into createStaticActor() doesn't have geometry for bone 0.  Returning static actor with no geometry.");
        return actor;
    }

    auto& geometryTransforms = bone0iter->second;

    bool isScaled = !eqVec(scale, glm::vec3(1.0f));
    bool isUniformScaled = isScaled
        ? (eq(scale.x, scale.y) && eq(scale.x, scale.z))
        : true;

    for(size_t geometry = 0; geometry < geometryTransforms.size(); geometry++) {
        auto& geometryTransform = geometryTransforms[geometry];
        auto& geomInst = *geometryTransforms[geometry].m_geometry;

        //scale the geometry about to be added
        if(isScaled) {
            if(geomInst.getType() == physx::PxGeometryType::eSPHERE) { 
                if(!isUniformScaled) {
                    LOG_ERROR("Physics Geometry passed into createStaticActor() contains a sphere and is being nonuniformly scaled.  Using x scale.");
                }

                geomInst = physx::PxSphereGeometry(static_cast<physx::PxSphereGeometry&>(geomInst).radius * scale.x);
            }
            else if(geomInst.getType() == physx::PxGeometryType::eCAPSULE) {
                if(!isUniformScaled) {
                    LOG_ERROR("Physics Geometry passed into createStaticActor() contains a capsule and is being nonuniformly scaled.  Using x scale.");
                }

                geomInst = physx::PxCapsuleGeometry(static_cast<physx::PxCapsuleGeometry&>(geomInst).radius * scale.x, 
                    static_cast<physx::PxCapsuleGeometry&>(geomInst).halfHeight * scale.x);
            }

            //TODO: the rest
        }

        physx::PxShape * shape = actor->createShape(geomInst, 
            *physXApi->getDefaultMaterial(),                //TODO: specify materials somehow
            physx::PxTransform(geometryTransform.m_offset, geometryTransform.m_rotation));      //TODO: handle offset and scale

        setGroupsShapeMask(*shape, geometryTransform.m_collisionMask);
    }

    return actor;
}
}