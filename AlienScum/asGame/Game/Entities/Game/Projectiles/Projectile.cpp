//
//  Projectile.cpp
//  Alien Scum
//
//  Created by  on 3/12/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#include "Projectile.h"
#include "../Targetable.h"
#include "../../EntityManager.h"
#include "../Ships/Fighter.h"


namespace asGame
{

Projectile::Projectile(Engine * engine, EntityManager * manager, illCollision::CollisionScene * collisionScene,
    const glm::mat4& transform, const Box<>& boundingBox,
    const glm::vec3& direction, const glm::mediump_float speed,
    unsigned int team, float damage)
    : Entity(engine, manager, false, true, false),
      m_speed(speed),
      m_team(team)
{
    m_direction = glm::normalize(direction);

    glm::quat quatDir = directionToQuat(m_direction);
    m_collisionNode = new illCollision::CollisionNode(createTransform(getTransformPosition(transform), quatDir), boundingBox, COLL_PROJECTILE, this);

    m_collisionNode->addToScene(collisionScene);
}

typedef glm::vec3 Vector;
typedef float T;

static bool GetCollision(Box<T> const box, Vector const lineStart, Vector const lineEnd)
{
	Vector const linemiddle = lineStart + (lineEnd - lineStart) * 0.5f;
	Vector const linevect = glm::normalize((lineEnd - lineStart));
	T halflength = glm::length(lineStart - lineEnd) * 0.5f;

	Vector const extent = box.m_max - box.m_min;
	Vector const center = box.getCenter();

	{
		const Vector e = extent * (T) 0.5;
		const Vector t = center - linemiddle;

		if ((fabs(t.x) > e.x + halflength * fabs(linevect.x)) ||
			(fabs(t.y) > e.y + halflength * fabs(linevect.y)) ||
			(fabs(t.z) > e.z + halflength * fabs(linevect.z)))
			return false;

		T r = e.y * abs(linevect.z) + e.z * abs(linevect.y);
		if (abs(t.y*linevect.z - t.z*linevect.y) > r)
			return false;

		r = e.x * abs(linevect.z) + e.z * abs(linevect.x);
		if (abs(t.z*linevect.x - t.x*linevect.z) > r)
			return false;

		r = e.x * abs(linevect.y) + e.y * abs(linevect.x);
		if (abs(t.x*linevect.y - t.y*linevect.x) > r)
			return false;

		return true;
	}
}

void Projectile::update(float seconds) {
    addUpdate();
	
   glm::vec3 position = getTransformPosition(m_collisionNode->getTransform());
    glm::vec3 destination = getTransformPosition(m_collisionNode->getTransform()) + m_direction * m_speed * seconds;

    //TODO: collision

    glm::mat4 transform = createTransform(destination, directionToQuat(m_direction));

    m_collisionNode->move(transform);

    //if outside level
    if(!Box<>(glm::vec3(0.0f), glm::vec3(2000.0f)).intersects(getTransformPosition(m_collisionNode->getTransform()))) {
        destroy();
    }


   for (auto jet : Fighter::Fighters)
   {
		auto box = jet->getCollisionNode()->getWorldBoundingVolume();

		if (jet->m_team != this->m_team && GetCollision(box, position, destination))
		{
			printf("HIT!");
			jet->die();
			break;
		}
   }


   //glm::mediump_float nearestCollisionDistance = 2.0f;
   //Pointer<Targetable> nearestCollision;
//
//   //find collision
//   /*for(list<Pointer<Targetable> >::iterator iter = targets.begin(); iter != targets.end(); iter++) {
//      //if on same team don't collide
//      if((*iter)->m_team == m_team) {
//         continue;
//      }
//
//      //check for collision against bounding box
//      glm::mediump_float collisionDistance = ((*iter)->getBoundingBox() + (*iter)->getPosition()).intersects(getPosition(), destination);
//
//      if(collisionDistance >= 0.0 && collisionDistance < nearestCollisionDistance) {
//         nearestCollision = (*iter);
//      }
//   }*/
//
//   //if found collision
//   if(!nearestCollision.isNull()) {
//      setPosition(getPosition() + (destination - getPosition()) * nearestCollisionDistance);
//      nearestCollision->m_health -= m_damage;
//
//      impact();
//      destroy();
//
//      return;
//   }
//   else {
//      setPosition(destination);
//   }
//
//   //if outside level
//   if(!Box<>(glm::vec3(0.0f), getManager()->getSceneDimensions()).intersects(getPosition())) {
//      destroy();
//   }
}
}
