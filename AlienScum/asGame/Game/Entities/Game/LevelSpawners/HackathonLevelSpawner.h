//
//  Bullet.h
//  Alien Scum
//
//  Created by Ilya Seletsky on 3/13/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#ifndef AS_HACKATHON_LEVEL_SPAWNER_H
#define AS_HACKATHON_LEVEL_SPAWNER_H

#include "LevelSpawnerBase.h"

namespace asGame {
class Turret;
    
class HackathonLevelSpawner : public LevelSpawnerBase {
public:
    HackathonLevelSpawner(Engine * engine, EntityManager * manager,
        illCollision::CollisionScene * collisionScene,
        illGraphics::GraphicsScene * graphicsScene,
        Turret * turret);

    virtual ~HackathonLevelSpawner() {}

    virtual void beginUpdate(float seconds);

private:
    float m_spawnTimer;
    Turret * m_turret;
};
}

#endif
