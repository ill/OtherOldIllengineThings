//
//  Turret.cpp
//  Alien Scum
//
//  Created by Ilya Seletsky on 3/11/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#include "Turret.h"
#include "../../../../illFramework/Input/InputManager.h"

#include "Projectiles/Bullet.h"

namespace asGame {

Turret::Turret(Engine * engine, EntityManager * manager,
    illCollision::CollisionScene * collisionScene,
    illGraphics::GraphicsScene * graphicsScene,
    const glm::mat4& transform)
    : Targetable(engine, manager, collisionScene, transform, Box<>(glm::vec3(-50.0f), glm::vec3(50.0f)), 0, 100.0f, false, true, false),
    m_collisionScene(collisionScene),
    m_graphicsScene(graphicsScene),
    m_isAlive(true),
    m_mgunFireInterval(0.0f),
    m_isFiringMgun(false)
{
#ifdef OS_DESKTOP
    m_horzLookListener.m_controller = this;
    m_vertLookListener.m_controller = this;

    m_inputContext.bindInput("HorizontalLook", &m_horzLookListener);
    m_inputContext.bindInput("VerticalLook", &m_vertLookListener);
#endif

    m_lookOrientationListener.m_controller = this;
    m_gunFireListener.m_controller = this;

    m_inputContext.bindInput("Fire", &m_gunFireListener);
    m_inputContext.bindInput("Look", &m_lookOrientationListener);

    getEngine()->m_inputManager->getInputContextStack(0)->pushInputContext(&m_inputContext);
}

void Turret::update(float seconds) {
    addUpdate();

    m_mgunFireInterval -= seconds;

    if(m_isFiringMgun) {
        if(m_mgunFireInterval <= 0.0f) {
            glm::vec3 scale;
            glm::mat3 rot;
            
            getTransformRotationScale(m_collisionNode->getTransform(), rot, scale);
            
            //for some reason bullet dir is backwards
            glm::vec3 bulletDir = mat3ToDirection(rot);
            
            new Bullet(getEngine(), getEntityManager(), getCollisionScene(), getGraphicsScene(),
                       m_collisionNode->getTransform(), -bulletDir,
                300.0f, m_team, 30.0f);

            m_mgunFireInterval = 0.1f;
        }
    }
}

void Turret::startFiring() {
    m_isFiringMgun = true;
}

void Turret::endFiring() {
    m_isFiringMgun = false;
}

}
