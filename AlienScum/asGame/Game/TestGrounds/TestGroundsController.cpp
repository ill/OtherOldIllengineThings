#include <glm/gtc/type_ptr.hpp>

#include "../../../illFrameWork/Util/osDef.h"
#include "../../../illFrameWork/Math/geomUtil.h"

#include "TestGroundsController.h"
#include "../Entities/GameUtil.h"
#include "../../../illFrameWork/Graphics/Objects/Camera/Camera.h"
#include "../../../illFrameWork/Graphics/Window.h"
#include "../../../illFrameWork/Input/InputManager.h"

#include "../../Engine.h"

#include "../../AsRenderer/Frontend/GraphicsScene.h"
#include "../../AsRenderer/Frontend/StaticMeshNode.h"

#if CURR_OS == OS_ANDROID || CURR_OS == OS_IOS || CURR_OS == OS_WIN
#include "../../AsRenderer/Backend/GLES2/RendererBackendGLES2.h"
#elif 0//TODO: add a check to osDef for windows phone, or use OS_WINDOWS //CURR_OS == OS_WINDOWS
//TODO: directX
#endif

#if CURR_OS == OS_IOS
#include "../../../illFrameWork/iOs/iOsFile.h"
#endif

namespace asGame {
TestGroundsController::TestGroundsController(Engine * engine)
    : m_engine(engine)
{
    m_lookOrientationListener.m_value = (void*) (&m_lookOrientation);
    m_inputContext.bindInput("Look", &m_lookOrientationListener);
    m_engine->m_inputManager->getInputContextStack(0)->pushInputContext(&m_inputContext);

#ifdef OS_DESKTOP
	m_horzLookListener.m_controller = this;
	m_vertLookListener.m_controller = this;

    m_inputContext.bindInput("HorizontalLook", &m_horzLookListener);
    m_inputContext.bindInput("VerticalLook", &m_vertLookListener);
	m_inputContext.bindInput("Fire", &m_mouseClickListener);   
#endif

    /*m_testMesh = engine->m_meshManager->getResource(engine->m_meshManager->getIdForLoadArgs(
        "assets/meshes/Hangar/Fighter.illmesh"
        ));*/

    /*m_testMaterial = engine->m_materialManager->getResource(engine->m_materialManager->getIdForLoadArgs(
        "assets/meshes/Hangar/FighterSkinTest.illmat"
        ));*/

    m_skyTextures[(int)illGraphics::RendererBackend::SkyboxTexture::TOP] = engine->m_textureManager->getResource(engine->m_textureManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
        illIOs::getPathForResource("purpSky_top", "illtxtr")
#else
        "assets/skies/purple/purpSky_top.illtxtr"
#endif
    ));

    m_skyTextures[(int)illGraphics::RendererBackend::SkyboxTexture::BOTTOM] = engine->m_textureManager->getResource(engine->m_textureManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
        illIOs::getPathForResource("purpSky_bottom", "illtxtr")
#else
        "assets/skies/purple/purpSky_bottom.illtxtr"
#endif
    ));

    m_skyTextures[(int)illGraphics::RendererBackend::SkyboxTexture::LEFT] = engine->m_textureManager->getResource(engine->m_textureManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
        illIOs::getPathForResource("purpSky_left", "illtxtr")
#else
        "assets/skies/purple/purpSky_left.illtxtr"
#endif
    ));

    m_skyTextures[(int)illGraphics::RendererBackend::SkyboxTexture::RIGHT] = engine->m_textureManager->getResource(engine->m_textureManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
        illIOs::getPathForResource("purpSky_right", "illtxtr")
#else
        "assets/skies/purple/purpSky_right.illtxtr"
#endif
    ));

    m_skyTextures[(int)illGraphics::RendererBackend::SkyboxTexture::FRONT] = engine->m_textureManager->getResource(engine->m_textureManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
        illIOs::getPathForResource("purpSky_front", "illtxtr")
#else
        "assets/skies/purple/purpSky_front.illtxtr"
#endif
    ));

    m_skyTextures[(int)illGraphics::RendererBackend::SkyboxTexture::BACK] = engine->m_textureManager->getResource(engine->m_textureManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
        illIOs::getPathForResource("purpSky_back", "illtxtr")
#else
        "assets/skies/purple/purpSky_back.illtxtr"
#endif
    ));

#if CURR_OS == OS_ANDROID || CURR_OS == OS_IOS || CURR_OS == OS_WIN
    m_rendererBackend = new illGraphics::RendererBackendGLES2(static_cast<illGraphics::GlBackend *>(m_engine->m_graphicsBackend));
#elif 0 //TODO: add a check to osDef for windows phone, or use OS_WINDOWS //CURR_OS == OS_WINDOWS
//TODO: directX
#endif

    m_rendererBackend->initialize(m_engine->m_shaderProgramManager);

    m_graphicsScene = new illGraphics::GraphicsScene(
        m_rendererBackend,
        m_engine->m_meshManager, m_engine->m_materialManager,
        glm::vec3(200.0f), glm::uvec3(10),
        glm::vec3(50.0f), glm::uvec3(40));

    for(int i = 0; i < 6; i++) {
        m_rendererBackend->m_skyBoxTextures[i] = m_skyTextures[i].get();
    }

    //put objects in the scene
    {
        illGraphics::StaticMeshNode * node = new illGraphics::StaticMeshNode(createTransform(glm::vec3(1000.0f + 100.0f, 1000.0f, 1000.0f)),
            Box<>(glm::vec3(-100.0f), glm::vec3(100.0f)),
            illGraphics::StaticMeshNode::OccluderType::LIMITED);
        node->addToScene(m_graphicsScene);

        node->m_meshId = m_engine->m_meshManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
            illIOs::getPathForResource("Fighter", "illmesh")
#else
            "assets/meshes/Hangar/Fighter.illmesh"
#endif
            );

        //primitive groups
        node->m_primitiveGroups.resize(1);

        //materials
        node->m_primitiveGroups[0].m_materialId = m_engine->m_materialManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
            illIOs::getPathForResource("FighterOrientationTestX", "illmat")
#else
            "assets/meshes/Hangar/FighterOrientationTestX.illmat"
#endif
        );

        node->m_primitiveGroups[0].m_visible = true;

        node->load(m_engine->m_meshManager, m_engine->m_materialManager);
    }

    {
        illGraphics::StaticMeshNode * node = new illGraphics::StaticMeshNode(createTransform(glm::vec3(1000.0f - 100.0f, 1000.0f, 1000.0f)),
            Box<>(glm::vec3(-100.0f), glm::vec3(100.0f)),
            illGraphics::StaticMeshNode::OccluderType::LIMITED);
        node->addToScene(m_graphicsScene);

        node->m_meshId = m_engine->m_meshManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
            illIOs::getPathForResource("Fighter", "illmesh")
#else
            "assets/meshes/Hangar/Fighter.illmesh"
#endif
            );

        //primitive groups
        node->m_primitiveGroups.resize(1);

        //materials
        node->m_primitiveGroups[0].m_materialId = m_engine->m_materialManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
            illIOs::getPathForResource("FighterOrientationTestXNeg", "illmat")
#else
            "assets/meshes/Hangar/FighterOrientationTestXNeg.illmat"
#endif
        );

        node->m_primitiveGroups[0].m_visible = true;

        node->load(m_engine->m_meshManager, m_engine->m_materialManager);
    }

    {
        illGraphics::StaticMeshNode * node = new illGraphics::StaticMeshNode(createTransform(glm::vec3(1000.0f, 1000.0f + 100.0f, 1000.0f)),
            Box<>(glm::vec3(-100.0f), glm::vec3(100.0f)),
            illGraphics::StaticMeshNode::OccluderType::LIMITED);
        node->addToScene(m_graphicsScene);

        node->m_meshId = m_engine->m_meshManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
            illIOs::getPathForResource("Fighter", "illmesh")
#else
            "assets/meshes/Hangar/Fighter.illmesh"
#endif
            );

        //primitive groups
        node->m_primitiveGroups.resize(1);

        //materials
        node->m_primitiveGroups[0].m_materialId = m_engine->m_materialManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
            illIOs::getPathForResource("FighterOrientationTestY", "illmat")
#else
            "assets/meshes/Hangar/FighterOrientationTestY.illmat"
#endif
        );

        node->m_primitiveGroups[0].m_visible = true;

        node->load(m_engine->m_meshManager, m_engine->m_materialManager);
    }

    {
        illGraphics::StaticMeshNode * node = new illGraphics::StaticMeshNode(createTransform(glm::vec3(1000.0f, 1000.0f - 100.0f, 1000.0f)),
            Box<>(glm::vec3(-100.0f), glm::vec3(100.0f)),
            illGraphics::StaticMeshNode::OccluderType::LIMITED);
        node->addToScene(m_graphicsScene);

        node->m_meshId = m_engine->m_meshManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
            illIOs::getPathForResource("Fighter", "illmesh")
#else
            "assets/meshes/Hangar/Fighter.illmesh"
#endif
            );

        //primitive groups
        node->m_primitiveGroups.resize(1);

        //materials
        node->m_primitiveGroups[0].m_materialId = m_engine->m_materialManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
            illIOs::getPathForResource("FighterOrientationTestYNeg", "illmat")
#else
            "assets/meshes/Hangar/FighterOrientationTestYNeg.illmat"
#endif
        );

        node->m_primitiveGroups[0].m_visible = true;

        node->load(m_engine->m_meshManager, m_engine->m_materialManager);
    }

    {
        illGraphics::StaticMeshNode * node = new illGraphics::StaticMeshNode(createTransform(glm::vec3(1000.0f, 1000.0f, 1000.0f + 100.0f)),
            Box<>(glm::vec3(-100.0f), glm::vec3(100.0f)),
            illGraphics::StaticMeshNode::OccluderType::LIMITED);
        node->addToScene(m_graphicsScene);

        node->m_meshId = m_engine->m_meshManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
            illIOs::getPathForResource("Fighter", "illmesh")
#else
            "assets/meshes/Hangar/Fighter.illmesh"
#endif
            );

        //primitive groups
        node->m_primitiveGroups.resize(1);

        //materials
        node->m_primitiveGroups[0].m_materialId = m_engine->m_materialManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
            illIOs::getPathForResource("FighterOrientationTestZ", "illmat")
#else
            "assets/meshes/Hangar/FighterOrientationTestZ.illmat"
#endif
        );

        node->m_primitiveGroups[0].m_visible = true;

        node->load(m_engine->m_meshManager, m_engine->m_materialManager);
    }

    {
        illGraphics::StaticMeshNode * node = new illGraphics::StaticMeshNode(createTransform(glm::vec3(1000.0f, 1000.0f, 1000.0f - 100.0f)),
            Box<>(glm::vec3(-100.0f), glm::vec3(100.0f)),
            illGraphics::StaticMeshNode::OccluderType::LIMITED);
        node->addToScene(m_graphicsScene);

        node->m_meshId = m_engine->m_meshManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
            illIOs::getPathForResource("Fighter", "illmesh")
#else
            "assets/meshes/Hangar/Fighter.illmesh"
#endif
            );

        //primitive groups
        node->m_primitiveGroups.resize(1);

        //materials
        node->m_primitiveGroups[0].m_materialId = m_engine->m_materialManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
            illIOs::getPathForResource("FighterOrientationTestZNeg", "illmat")
#else
            "assets/meshes/Hangar/FighterOrientationTestZNeg.illmat"
#endif
        );

        node->m_primitiveGroups[0].m_visible = true;

        node->load(m_engine->m_meshManager, m_engine->m_materialManager);
    }
}

TestGroundsController::~TestGroundsController() {
}

void TestGroundsController::update(float seconds) {

#ifdef OS_DESKTOP
	m_mouseClickListener.update();
#endif

    m_entityManager.beginUpdate(seconds);

    m_entityManager.update(seconds);

    m_entityManager.endUpdate(seconds);
}


void TestGroundsController::updateSound(float seconds) {
}

void TestGroundsController::render() {
    LOG_DEBUG("RENDER!");

    illGraphics::Camera camera;

    camera.setPerspectiveTransform(createTransform(glm::vec3(1000.0f), m_lookOrientation),
        m_engine->m_window->getAspectRatio(),
        illGraphics::DEFAULT_FOV, illGraphics::DEFAULT_NEAR, illGraphics::DEFAULT_FAR);

    camera.setViewport(glm::ivec2(0, 0), vec2cast<unsigned int, int>(m_engine->m_window->getResolution()));

    LOG_DEBUG("RENDER!");

	m_graphicsScene->setupFrame();
    m_graphicsScene->render(camera);
}
}
