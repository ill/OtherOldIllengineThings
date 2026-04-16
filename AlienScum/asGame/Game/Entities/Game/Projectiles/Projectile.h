//
//  Projectile.h
//  Alien Scum
//
//  Created by  on 3/12/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#ifndef AS_PROJECTILE_H
#define AS_PROJECTILE_H

#include "../../Entity.h"
#include "../../../../AsCollision/CollisionNode.h"

namespace asGame {
const illCollision::CollisionNode::Type COLL_PROJECTILE = 6969;   //This should probably be a GUID

class Projectile: public Entity {
public:
    virtual ~Projectile() {
    }

    virtual void update(float seconds);

protected:
    Projectile(Engine * engine, EntityManager * manager, illCollision::CollisionScene * collisionScene,
        const glm::mat4& transform, const Box<>& boundingBox,
        const glm::vec3& direction, const glm::mediump_float speed,
        unsigned int team, float damage);

    virtual void impact() = 0;

    glm::vec3 m_direction;
    glm::mediump_float m_speed;

    float m_damage;

    unsigned int m_team;

    illCollision::CollisionNode * m_collisionNode;
};
}

#endif
