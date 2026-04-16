#include "TestPlayer.h"

namespace Coma {
TestPlayer::TestPlayer(EntityManager * entityManager, Engine * engine, physx::PxScene * physicsScene, const glm::vec3& position, const glm::vec3& lookEuler)
    : Entity(entityManager, false, true, false)
{

}

void TestPlayer::update(float seconds) {
}
}