//
//  Bullet.cpp
//  Alien Scum
//
//  Created by Ilya Seletsky on 3/13/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#include "HackathonLevelSpawner.h"
#include "../Ships/Fighter.h"
#include "../Turret.h"

#include "../../../../../illFramework/Logging/logging.h"

namespace asGame {
HackathonLevelSpawner::HackathonLevelSpawner(Engine * engine, EntityManager * manager,
    illCollision::CollisionScene * collisionScene,
    illGraphics::GraphicsScene * graphicsScene,
    Turret * turret)
    : LevelSpawnerBase(engine, manager, collisionScene, graphicsScene),
      m_spawnTimer(0.0f),
    m_turret(turret)
{
}

void HackathonLevelSpawner::beginUpdate(float seconds) {
    LevelSpawnerBase::beginUpdate(seconds);
    m_spawnTimer -= seconds;

    if(m_spawnTimer <= 0.0f) {
        new Fighter(getEngine(), getEntityManager(), getCollisionScene(), getGraphicsScene(),
            createTransform(randomVec3(glm::vec3(500.0f), glm::vec3(1500.0f))), m_turret->getRefCountPtr().as<Targetable>());

        m_spawnTimer = 0.5f;//5.0f;
    }
}
}
