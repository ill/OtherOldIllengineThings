//
//  Turret.h
//  Alien Scum
//
//  Created by Ilya Seletsky on 3/11/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#ifndef AS_TURRET_H
#define AS_TURRET_H

#include "../../../../illFramework/Logging/logging.h"

#include "Targetable.h"
#include "../../../../illFramework/Input/InputContext.h"
#include "../../../../illFramework/Input/Listeners/ValueListener.h"
#include "../../../../illFramework/Input/Listeners/StateListener.h"
#include "../../../../illFramework/Input/Listeners/RangeListener.h"

namespace illGraphics {
class Mesh;
class GraphicsScene;
}

namespace asGame {

class Turret: public Targetable {
public:

    Turret(Engine * engine, EntityManager * manager,
        illCollision::CollisionScene * collisionScene,
        illGraphics::GraphicsScene * graphicsScene,
        const glm::mat4& transform);

    virtual ~Turret() {
    }

    void update(float seconds);

    inline bool isAlive() const {
        return m_isAlive;
    }

    void die() {
        m_isAlive = false;
    }

    void startFiring();
    void endFiring();

    inline illCollision::CollisionScene * getCollisionScene() const {
        return m_collisionScene;
    }

    inline illGraphics::GraphicsScene * getGraphicsScene() const {
        return m_graphicsScene;
    }

private:
    illCollision::CollisionScene * m_collisionScene;
    illGraphics::GraphicsScene * m_graphicsScene;

private:
    struct LookOrientationListener : public illInput::ValueListener {
        LookOrientationListener()
            : m_controller(NULL)    //Set this in the constructor of Turret
        {}
        
        virtual void onChange(CopiedData value) {
            if(m_controller->isAlive()) {
                const glm::mat3 * rot = (glm::mat3 *)value.m_data;
                glm::mat4 xform = createTransform(getTransformPosition(m_controller->m_collisionNode->getTransform()), *rot);
                
                m_controller->m_collisionNode->move(xform);
            }
        }
        
        Turret * m_controller;
    };

#ifdef OS_DESKTOP

    struct HorzLook : public illInput::RangeListener {
        HorzLook() 
            : RangeListener()
        {}

        virtual ~HorzLook() {}

        void onChange(float value) {
			
            if(m_controller->isAlive()) {
                m_controller->m_collisionNode->move(glm::rotate(m_controller->m_collisionNode->getTransform(), value * 0.1f, glm::vec3(0.0f, -1.0f, 0.0f)));
			}
        }

        Turret * m_controller;
    };

    struct VertLook : public illInput::RangeListener {
        VertLook()
            : RangeListener()
        {}

        virtual ~VertLook() {}

        void onChange(float value) {
            if(m_controller->isAlive()) {
                m_controller->m_collisionNode->move(glm::rotate(m_controller->m_collisionNode->getTransform(), value * 0.1f, glm::vec3(-1.0f, 0.0f, 0.0f)));
			}
        }

        Turret * m_controller;
    };

#endif

    struct GunFire : public illInput::StateListener
    {
        GunFire()
        {}

        virtual ~GunFire()
        {}

        void onRelease()
        {
            isFiring = false;
            m_controller->m_isFiringMgun = false;
            printf("Ended firing\n");
        }

        void onPress()
        {
            isFiring = true;
            m_controller->m_isFiringMgun = true;
            printf("Started firing\n");
        }

        bool isFiring = false;

        Turret * m_controller;
    };
    
    bool m_isAlive;
    
    illInput::InputContext m_inputContext;
    LookOrientationListener m_lookOrientationListener;

    GunFire m_gunFireListener;

    bool m_isFiringMgun;
    float m_mgunFireInterval;

#ifdef OS_DESKTOP
    HorzLook m_horzLookListener;
    VertLook m_vertLookListener;
#endif
};
}

#endif
