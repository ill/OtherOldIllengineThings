#ifndef COMA_TEST_PLAYER_H_
#define COMA_TEST_PLAYER_H_

#include <glm/glm.hpp>
#include "Entity.h"
#include "../../../illFramework/PhysX/PhysXApi.h"

namespace illGraphics {
class GraphicsScene;
}

namespace Coma {
struct Engine;

class TestPlayer : public Entity {
public:
    TestPlayer(EntityManager * entityManager, Engine * engine, physx::PxScene * physicsScene, const glm::vec3& position, const glm::vec3& lookEuler);

    virtual ~TestPlayer() {}

    virtual void update(float seconds);

    physx::PxController* m_characterController;
    glm::vec3 m_lookEuler;
};
}

#endif