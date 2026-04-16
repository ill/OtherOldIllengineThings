//
//  Bullet.cpp
//  Alien Scum
//
//  Created by Ilya Seletsky on 3/13/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#include "LevelSpawnerBase.h"

namespace asGame {
LevelSpawnerBase::LevelSpawnerBase(Engine * engine, EntityManager * manager,
    illCollision::CollisionScene * collisionScene,
    illGraphics::GraphicsScene * graphicsScene)
    : Entity(engine, manager, true, false, false),
    m_collisionScene(collisionScene),
    m_graphicsScene(graphicsScene)
{

}

void LevelSpawnerBase::beginUpdate(float seconds) {
    addBeginUpdate();
}
}
