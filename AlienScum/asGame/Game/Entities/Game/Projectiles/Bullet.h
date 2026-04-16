//
//  Bullet.h
//  Alien Scum
//
//  Created by Ilya Seletsky on 3/13/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#ifndef AS_BULLET_H
#define AS_BULLET_H

#include "Projectile.h"
#include "../../../../AsRenderer/Frontend/GraphicsNode.h"

namespace asGame {
   class Bullet : public Projectile {
   public:
      Bullet(Engine * engine, EntityManager * manager,
          illCollision::CollisionScene * collisionScene,
          illGraphics::GraphicsScene * graphicsScene,
          const glm::mat4& transform, const glm::vec3& direction,
          const glm::mediump_float speed,
          unsigned int team, float damage);
      
      virtual ~Bullet() {}
      
      virtual void update(float seconds);

   protected:      
      virtual void impact() {};

      illGraphics::StaticMeshNode * m_staticMeshNode;
   };
}

#endif
