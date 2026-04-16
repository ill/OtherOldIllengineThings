#ifndef AS_TEST_GROUNDS_CONTROLLER_H_
#define AS_TEST_GROUNDS_CONTROLLER_H_

#include "../../GameControllerBase.h"
#include "../Entities/EntityManager.h"

#include "../../../illFrameWork/Graphics/Objects/Model/Mesh.h"
#include "../../../illFrameWork/Graphics/Objects/Material/Material.h"
#include "../../../illFrameWork/Graphics/Objects/Material/Texture.h"

#include "../../../illFramework/Input/InputContext.h"
#include "../../../illFramework/Input/Listeners/ValueSetListener.h"

#ifdef OS_DESKTOP
#include "../../../illFramework/Input/Listeners/RangeListener.h"
#include "../../../illFramework/Input/Listeners/StateListener.h"
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/transform.hpp>
#include <glm/gtx/euler_angles.hpp>
#endif


namespace illGraphics {
class RendererBackend;
class GraphicsScene;
}

namespace asGame {
struct Engine;

class TestGroundsController : public GameControllerBase {
public:
    TestGroundsController(Engine * engine);

    virtual ~TestGroundsController();

    void update(float seconds);

    void updateSound(float seconds);

    void render();

#ifdef OS_DESKTOP

    struct HorzLook : public illInput::RangeListener {
        HorzLook() 
            : RangeListener()
        {}

        virtual ~HorzLook() {}

        void onChange(float value) {
            //if(m_controller->m_lookMode) {
                m_controller->m_lookOrientation = (glm::mat3) glm::rotate((glm::mat4) m_controller->m_lookOrientation, value * 0.1f, glm::vec3(0.0f, -1.0f, 0.0f));
            //}
            //else {                  //eueler mode
            //    m_controller->m_eulerAngles.y -= value * 0.1f;
            //}
        }

        TestGroundsController * m_controller;
    };

    struct VertLook : public illInput::RangeListener {
        VertLook()
            : RangeListener()
        {}

        virtual ~VertLook() {}

        void onChange(float value) {
            //if(m_controller->m_lookMode) {
                m_controller->m_lookOrientation = (glm::mat3) glm::rotate((glm::mat4) m_controller->m_lookOrientation, value * 0.1f, glm::vec3(-1.0f, 0.0f, 0.0f));
            //}
            //else {                  //eueler mode                
            //    m_controller->m_eulerAngles.x -= value * 0.1f;

            //    if(m_controller->m_eulerAngles.x > 90) {
            //        m_controller->m_eulerAngles.x = 90;
            //    }

            //    if(m_controller->m_eulerAngles.x < -90) {
            //        m_controller->m_eulerAngles.x = -90;
            //    }
            //}
        }

        TestGroundsController * m_controller;
    };

	struct GunFire : public illInput::StateListener
	{
		GunFire()
		{}

		virtual ~GunFire()
		{}

		void onRelease()
		{
			isFiring = false;
		}

		void onPress()
		{
			isFiring = true;
		}

		bool isFiring = false;

		void update()
		{
			if (isFiring)
				printf("Firing!\n");
		}
	};

#endif

private:
    illInput::InputContext m_inputContext;

    glm::mat3 m_lookOrientation;
    illInput::ValueSetListener m_lookOrientationListener;

    Engine * m_engine;
    EntityManager m_entityManager;

    RefCountPtr<illGraphics::Material> m_testMaterial;
    RefCountPtr<illGraphics::Mesh> m_testMesh;

    RefCountPtr<illGraphics::Texture> m_skyTextures[6];

    illGraphics::RendererBackend * m_rendererBackend;
    illGraphics::GraphicsScene * m_graphicsScene;
	
#ifdef OS_DESKTOP
    HorzLook m_horzLookListener;
    VertLook m_vertLookListener;
	GunFire m_mouseClickListener;
#endif

};
}

#endif
