//
//  Targetable.h
//  Alien Scum
//
//  Created by  on 3/12/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#ifndef AS_GAME_TARGETABLE_H_
#define AS_GAME_TARGETABLE_H_

#include "../Entity.h"
#include "../../../AsCollision/CollisionNode.h"

namespace asGame {
const illCollision::CollisionNode::Type COLL_TARGETABLE = 1337;   //This should probably be a GUID

class Targetable: public Entity {
public:
    virtual ~Targetable() {
    }

    float m_health;
    unsigned int m_team;

    void setHealth(float health) {
        m_health = health;

        if (m_health < 0) {
            die();
        }
    }

    virtual void die() = 0;

    inline const illCollision::CollisionNode * getCollisionNode() const {
        return m_collisionNode;
    }

protected:
    Targetable(Engine * engine, EntityManager * manager, illCollision::CollisionScene * collisionScene,
        const glm::mat4& transform, const Box<>& boundingBox,
        unsigned int team, float health,
        bool addBeginUpdate = false, bool addUpdate = false, bool addEndUpdate = false);

    illCollision::CollisionNode * m_collisionNode;
};
}

#endif
