//
//  EnemyShip.h
//  Alien Scum
//
//  Created by Ilya Seletsky on 3/11/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#ifndef AS_SHIP_BASE_H
#define AS_SHIP_BASE_H

#include "../Targetable.h"

namespace asGame {
class ShipBase: public Targetable {
public:
    ShipBase(Engine * engine, EntityManager * manager,
        illCollision::CollisionScene * collisionScene,
        const glm::mat4& transform, const Box<>& boundingBox,
        unsigned int team, float health,
        /*RefCountPtr<Targetable> target,*/         //TODO: eventually make the ships acquire a target instead of passing in the turret
        bool addBeginUpdate = false, bool addUpdate = false, bool addEndUpdate = false);

    virtual ~ShipBase() {
    }

    virtual void die() {
        destroy();
    }

protected:
    RefCountPtr<Targetable> m_target;
};
}

#endif
