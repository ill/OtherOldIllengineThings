#ifndef COMA_GAME_UTIL_H_
#define COMA_GAME_UTIL_H_

#include "../../../illFramework/PhysX/PhysXApi.h"
#include "../../../illFramework/PhysX/Geometry/PhysicsGeometry.h"

namespace Coma {

physx::PxRigidStatic * createStaticActor(illPhysX::PhysXApi * physXApi, illPhysX::PhysicsGeometry * physicsGeometry, const glm::mat4& transform);

}

#endif