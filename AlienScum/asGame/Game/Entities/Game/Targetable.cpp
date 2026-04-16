//
//  Targetable.cpp
//  Alien Scum
//
//  Created by  on 3/12/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#include "Targetable.h"

namespace asGame {
Targetable::Targetable(Engine * engine, EntityManager * manager, illCollision::CollisionScene * collisionScene,
    const glm::mat4& transform, const Box<>& boundingBox,
    unsigned int team, float health,
    bool addBeginUpdate, bool addUpdate, bool addEndUpdate)
    : Entity(engine, manager, addBeginUpdate, addUpdate, addEndUpdate),
    m_team(team),
    m_health(health)
{
    m_collisionNode = new illCollision::CollisionNode(transform, boundingBox, COLL_TARGETABLE, this);
    m_collisionNode->addToScene(collisionScene);
}
}

