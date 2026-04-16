//
//  Bullet.cpp
//  Alien Scum
//
//  Created by Ilya Seletsky on 3/13/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#include <glm/gtx/quaternion.hpp>

#include "../../../../AsRenderer/Frontend/StaticMeshNode.h"
#include "Bullet.h"

#include "../../../../../illFrameWork/Util/osDef.h"

#if CURR_OS == OS_IOS
#include "../../../../../illFrameWork/iOs/iOsFile.h"
#endif

namespace asGame {
Bullet::Bullet(Engine * engine, EntityManager * manager,
    illCollision::CollisionScene * collisionScene,
    illGraphics::GraphicsScene * graphicsScene,
    const glm::mat4& transform, const glm::vec3& direction,
    const glm::mediump_float speed,
    unsigned int team, float damage)
    : Projectile(engine, manager, collisionScene, transform, Box<>(glm::vec3(-10.0f), glm::vec3(10.0f)), direction, speed, team, damage)
{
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
        illIOs::getPathForResource("bullet", "illmat")
#else
        "assets/meshes/Hangar/bullet.illmat"
#endif
    );

    m_staticMeshNode->m_primitiveGroups[0].m_visible = true;

    m_staticMeshNode->load(getEngine()->m_meshManager, getEngine()->m_materialManager);
}

void Bullet::update(float seconds) {
    Projectile::update(seconds);

    m_staticMeshNode->move(m_collisionNode->getTransform());
}

}

//
//Bullet::Bullet(Scene::SceneManager * manager, const glm::vec3& position, const glm::vec3& direction, unsigned int team)
//   : Projectile(manager, position, Box<>(glm::vec3(-0.1f), glm::vec3(0.1f)), direction, 0.7f, team, 2.0f)
//{
//   m_model = Video::staticMeshManager->getResource("Bullet");
//   m_skin = Video::textureManager->getResource("BulletSkin");
//}
//
//void Bullet::render(Video::RenderArgs& renderArgs) {
//   glm::quat dir = directionToQuat(m_direction);
//
//   renderArgs.addStaticMesh(createTransform(getPosition(), directionToQuat(m_direction)), m_model.get(), m_skin.get(), false);
//}
