#ifndef ILL_PHYSX_UTIL_H_
#define ILL_PHYSX_UTIL_H_

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>
#include <PxPhysicsAPI.h>

enum class PhysicsType {
    SOLID,                  ///< solid wall, or solid moving platform
    GENERIC,                ///< a generic object, like a box
    ITEM,                   ///< an item, like a weapon or a box of ammo
    RAGDOLL,                ///< a dead character's ragdoll
    CHARACTER,              ///< a living character
    PROJECTILE,             ///< a bullet, rocket, fireball, etc...
    DEBRIS,                 ///< debris like tiny inconsequential garbage or other things used only for decoration

    GEN_ROOM,               ///< random level genarator room interection geometry, so rooms don't intersect other rooms
    GEN_DECORATION          ///< random level genarator decoration interection geometry, so decorations don't intersect other decorations
};

inline glm::vec3 pxToGlm(const physx::PxVec3& value) {
    return glm::vec3(value.x, value.y, value.z);
}

inline physx::PxVec3 glmToPx(const glm::vec3& value) {
    return physx::PxVec3(value.x, value.y, value.z);
}

inline glm::quat pxToGlm(const physx::PxQuat& value) {
    return glm::quat(value.w, value.x, value.y, value.z);
}

inline physx::PxQuat glmToPx(const glm::quat& value) {
    return physx::PxQuat(value.x, value.y, value.z, value.w);
}

inline glm::mat3 pxToGlm(const physx::PxMat33& value) {
    return glm::mat3(
        glm::vec3(value.column0.x, value.column0.y, value.column0.z),
        glm::vec3(value.column1.x, value.column1.y, value.column1.z),
        glm::vec3(value.column2.x, value.column2.y, value.column2.z));
}

inline physx::PxMat33 glmToPx(const glm::mat3& value) {
    return physx::PxMat33(
        physx::PxVec3(value[0].x, value[0].y, value[0].z),
        physx::PxVec3(value[1].x, value[1].y, value[1].z),
        physx::PxVec3(value[2].x, value[2].y, value[2].z));
}

inline glm::mat4 pxToGlm(const physx::PxMat44& value) {
    return glm::mat4(
        glm::vec4(value.column0.x, value.column0.y, value.column0.z, value.column0.w),
        glm::vec4(value.column1.x, value.column1.y, value.column1.z, value.column1.w),
        glm::vec4(value.column2.x, value.column2.y, value.column2.z, value.column2.w),
        glm::vec4(value.column3.x, value.column3.y, value.column3.z, value.column3.w));
}

inline physx::PxMat44 glmToPx(const glm::mat4& value) {
    return physx::PxMat44(
        physx::PxVec4(value[0].x, value[0].y, value[0].z, value[0].w),
        physx::PxVec4(value[1].x, value[1].y, value[1].z, value[0].w),
        physx::PxVec4(value[2].x, value[2].y, value[2].z, value[0].w),
        physx::PxVec4(value[3].x, value[3].y, value[3].z, value[0].w));
}

/**
Creates a physics group mask for use in the filtering shader.
Objects can have a mask of groups they belong to, and what groups they collide with.
*/
inline physx::PxGroupsMask createGroupsMask(physx::PxU32 selfGroups, physx::PxU32 collisionGroups) {
    physx::PxGroupsMask res;

    res.bits0 = (physx::PxU16)(selfGroups & 0xffff);
	res.bits1 = (physx::PxU16)(selfGroups >> 16);
	res.bits2 = (physx::PxU16)(collisionGroups & 0xffff);
	res.bits3 = (physx::PxU16)(collisionGroups >> 16);

    return res;
}

/**
Similar to PxSetGroupsMask only it sets this for the individual shape instead of the entire actor
Based on a snippet from ExtDefaultSimulationFilterShader.cpp
*/
inline void setGroupsShapeMask(physx::PxShape& shape, const physx::PxGroupsMask& mask) {    
    //the PxGroupsMask to PxFilterData conversion, would be nice if they made an externally accessible util method or something
    physx::PxFilterData fd;
    fd.word2 = mask.bits0 | (mask.bits1 << 16);
	fd.word3 = mask.bits2 | (mask.bits3 << 16);
    
    // retrieve current group
	physx::PxFilterData tmp = shape.getSimulationFilterData();
	fd.word0 = tmp.word0;

	// set new filter data
	shape.setSimulationFilterData(fd);
}

#endif