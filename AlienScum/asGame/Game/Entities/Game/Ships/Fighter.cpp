//
//  EnemyShip.cpp
//  Alien Scum
//
//  Created by Ilya Seletsky on 3/11/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#include <glm/gtx/quaternion.hpp>
#include <glm/gtx/random.hpp>

#include "../../../../AsRenderer/Frontend/StaticMeshNode.h"
#include "Fighter.h"

#include "../../../../../illFrameWork/Util/osDef.h"

#if CURR_OS == OS_IOS
#include "../../../../../illFrameWork/iOs/iOsFile.h"
#endif

using namespace asGame;

 std::vector<Fighter *> Fighter::Fighters;

Fighter::Fighter(Engine * engine, EntityManager * manager,
    illCollision::CollisionScene * collisionScene,
    illGraphics::GraphicsScene * graphicsScene,
    const glm::mat4& transform,
    RefCountPtr<Targetable> target)
    : ShipBase(engine, manager,
        collisionScene,
        transform, Box<>(glm::vec3(-25.0f), glm::vec3(25.0f)),
        1, 10.0f,
        /*target,*/
        false, true, false)
{
    m_target = target;  //TODO: this should be set in BaseShip but for some reason the target is resetting
    
    glm::quat direction = directionToQuat(toTarget());
    m_shipOrientation = LerpTransform<glm::quat>(direction, direction, 0.0f, 0.0f);
    direction = m_shipOrientation.mix();
    m_collisionNode->move(createTransform(getTransformPosition(m_collisionNode->getTransform()), direction));

    m_staticMeshNode = new illGraphics::StaticMeshNode(m_collisionNode->getTransform(), m_collisionNode->getBoundingVolume(), illGraphics::StaticMeshNode::OccluderType::LIMITED);
    m_staticMeshNode->addToScene(graphicsScene);

    m_staticMeshNode->m_meshId = getEngine()->m_meshManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
        illIOs::getPathForResource("Fighter", "illmesh")
#else
        "assets/meshes/Hangar/Fighter.illmesh"
#endif
        );

    //primitive groups
    m_staticMeshNode->m_primitiveGroups.resize(1);

    //materials
    m_staticMeshNode->m_primitiveGroups[0].m_materialId = getEngine()->m_materialManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
        illIOs::getPathForResource("FighterSkin", "illmat")
#else
        "assets/meshes/Hangar/FighterSkin.illmat"
#endif
    );

    m_staticMeshNode->m_primitiveGroups[0].m_visible = true;

    m_staticMeshNode->load(getEngine()->m_meshManager, getEngine()->m_materialManager);
    
    flyIn();
	Fighters.push_back(this);
}

void Fighter::update(float seconds) {
    addUpdate();
    
    //some AI
    glm::mediump_float targetDist = glm::distance(getTransformPosition(m_collisionNode->getTransform()), getTransformPosition(m_target->getCollisionNode()->getTransform()));
    
    switch(m_state) {
        case ST_FLY_IN:
            if(targetDist <= 100.0f) {
                sidePass();
            }
            else if(targetDist <= 500.0f) {
                fire();
            }
            
            break;
            
        case ST_SIDE_PASS:
            
            if(targetDist >= 200.0f) {
                flyIn();
            }
            
            break;
            
        case ST_ATTACK:
            
            break;
            
        case ST_PULL_BACK:
            
            break;
    }
    
    m_shipOrientation.update(seconds);
    
    glm::quat currentOrientation = m_shipOrientation.mix();
    glm::vec3 shipDirection = quatToDirection(currentOrientation);
    
    glm::mat4 nextXform = m_collisionNode->getTransform();
    nextXform = createTransform(getTransformPosition(nextXform) + shipDirection * m_speed * seconds, currentOrientation);
    
    m_collisionNode->move(nextXform);
    m_staticMeshNode->move(nextXform);
}

void Fighter::fire() {
    /*if(m_fireTime <= 0.0f && m_burstTime <= 0.0f) {
        m_fireTime = 4.0f;
        m_burstNum += 1;
        
        new Bullet(getManager(), getPosition(), quatToDirectionFlipHack(m_shipOrientation.mix()), m_team);
    }
    
    if(m_burstNum >= 8) {
        m_burstNum = 0;
        m_burstTime = 50.0f;
    }*/
}

void Fighter::flyIn() {
    m_state = ST_FLY_IN;
    m_speed = 100.0f;
    
    m_shipOrientation.reset(directionToQuat(toTarget()), 0.75f);
}

void Fighter::sidePass() {
    m_state = ST_SIDE_PASS;
    m_speed = 100.00f;
    
    glm::vec3 perpendicularAxis = glm::normalize(randomVec3(glm::vec3(-1.0f), glm::vec3(1.0f)));//glm::normalizedRand3<glm::mediump_float>();
    glm::vec3 targetDir = toTarget();
    
    perpendicularAxis = glm::normalize(perpendicularAxis - targetDir * glm::dot(perpendicularAxis, targetDir));
    
    m_shipOrientation.reset(directionToQuat(glm::cross(targetDir, perpendicularAxis)), 0.75f);
}

void Fighter::attack() {
    m_state = ST_ATTACK;
    m_speed = 100.0f;
    
    m_shipOrientation.reset(directionToQuat(toTarget()), 0.75f);
}

void Fighter::pullBack() {
    m_state = ST_PULL_BACK;
    m_speed = 200.0f;
    
    m_shipOrientation.reset(-directionToQuat(toTarget()), 0.75f);
}
