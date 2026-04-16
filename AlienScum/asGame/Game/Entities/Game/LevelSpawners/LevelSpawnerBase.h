//
//  Bullet.h
//  Alien Scum
//
//  Created by Ilya Seletsky on 3/13/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#ifndef AS_LEVEL_SPAWNER_BASE_H
#define AS_LEVEL_SPAWNER_BASE_H

#include "../../Entity.h"

namespace illGraphics {
class GraphicsScene;
}

namespace illCollision {
class CollisionScene;
}

namespace asGame {
class LevelSpawnerBase : public Entity {
public:
    LevelSpawnerBase(Engine * engine, EntityManager * manager,
        illCollision::CollisionScene * collisionScene,
        illGraphics::GraphicsScene * graphicsScene);

    virtual ~LevelSpawnerBase() {}

    virtual void beginUpdate(float seconds);

    inline illCollision::CollisionScene * getCollisionScene() const {
        return m_collisionScene;
    }

    inline illGraphics::GraphicsScene * getGraphicsScene() const {
        return m_graphicsScene;
    }

private:
    illCollision::CollisionScene * m_collisionScene;
    illGraphics::GraphicsScene * m_graphicsScene;
};
}

#endif
