//
//  EnemyShip.h
//  Alien Scum
//
//  Created by Ilya Seletsky on 3/11/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#ifndef AS_FIGHTER_H
#define AS_FIGHTER_H

#include "ShipBase.h"
#include "../../../../AsRenderer/Frontend/GraphicsNode.h"
#include "../../../../../illFramework/Math/LerpTransform.h"

#include "../../../../../illFramework/Graphics/Renderer/Frontend/StaticMeshNode.h"

#include <algorithm>

namespace asGame {
class Fighter: public ShipBase {
public:
    Fighter(Engine * engine, EntityManager * manager,
        illCollision::CollisionScene * collisionScene,
        illGraphics::GraphicsScene * graphicsScene,
        const glm::mat4& transform,
        RefCountPtr<Targetable> target);

    virtual ~Fighter() {
    }

    virtual void update(float seconds);
    
    void die() {
		this->m_collisionNode->move(glm::translate(glm::vec3(100000000, 0, 0)));
		this->m_staticMeshNode->move(glm::translate(glm::vec3(100000000, 0, 0)));
        destroy();

		Fighters.erase( std::remove( std::begin(Fighters), std::end(Fighters), this ), std::end(Fighters) );
    }

	virtual bool isFighterJet()
	{
		return true;
	}

	static std::vector<Fighter *> Fighters;

protected:
    enum State {
        ST_FLY_IN,        //the enemy just spawned and is flying towards the player possibly at a slightly off angle
        ST_SIDE_PASS,     //the enemy is flying sideways to come in and swarm on you later
        ST_ATTACK,        //flying at player doing an attack
        ST_PULL_BACK      //flying back away from the player
    };
    
    /**
     Gets the direction facing the target
     */
    inline const glm::vec3 toTarget() {
        return glm::normalize(getTransformPosition(m_target->getCollisionNode()->getTransform())
                              - getTransformPosition(getCollisionNode()->getTransform()));
    }
    
    void flyIn();
    void sidePass();
    void attack();
    void pullBack();
    
    void fire();
    
    State m_state;
    
    RefCountPtr<Targetable> m_target;
    
    glm::mediump_float m_speed;
    LerpTransform<glm::quat> m_shipOrientation;
    
    illGraphics::StaticMeshNode * m_staticMeshNode;
};
}

#endif
