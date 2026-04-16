//
//  EnemyShip.cpp
//  Alien Scum
//
//  Created by Ilya Seletsky on 3/11/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#include <glm/gtx/quaternion.hpp>
#include <glm/gtx/random.hpp>

#include "ShipBase.h"

namespace asGame {

ShipBase::ShipBase(Engine * engine, EntityManager * manager,
    illCollision::CollisionScene * collisionScene,
    const glm::mat4& transform, const Box<>& boundingBox,
    unsigned int team, float health,
    /*RefCountPtr<Targetable> target,*/
    bool addBeginUpdate, bool addUpdate, bool addEndUpdate)
    : Targetable(engine, manager, collisionScene,
        transform, boundingBox,
        team, health,
        addBeginUpdate, addUpdate, addEndUpdate)
{
    //m_target = target;
}


}
