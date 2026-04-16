#include <glm/gtc/type_ptr.hpp>

#include "../../../illFrameWork/Util/osDef.h"
#include "../../../illFrameWork/Math/geomUtil.h"

#include "SinglePlayerController.h"
#include "../Entities/EntityManager.h"
#include "../Entities/GameUtil.h"
#include "../../../illFrameWork/Graphics/Objects/Camera/Camera.h"
#include "../../../illFrameWork/Graphics/Window.h"
#include "../../../illFrameWork/Input/InputManager.h"

#include "../../Engine.h"

#include "../../AsRenderer/Frontend/GraphicsScene.h"
#include "../../AsCollision/CollisionScene.h"

#include "../Entities/Game/Ships/Fighter.h"
#include "../Entities/Game/LevelSpawners/HackathonLevelSpawner.h"

#if CURR_OS == OS_ANDROID || CURR_OS == OS_IOS || CURR_OS == OS_WIN
#include "../../AsRenderer/Backend/GLES2/RendererBackendGLES2.h"
#elif 0 //TODO: add a check to osDef for windows phone, or use OS_WINDOWS //CURR_OS == OS_WINDOWS
//TODO: directX
#endif

#if CURR_OS == OS_IOS
#include "../../../illFrameWork/iOs/iOsFile.h"
#endif

namespace asGame {
SinglePlayerController::SinglePlayerController(Engine * engine)
    : m_engine(engine)
{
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
        glm::vec3(200.0f), glm::uvec3(10));

    m_collisionScene = new illCollision::CollisionScene(
        glm::vec3(200.0f), glm::uvec3(10));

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
	
	engine->m_textureManager->getResource(engine->m_textureManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
        illIOs::getPathForResource("bullet", "illtxtr")
#else
        "assets/meshes/hangar/bullet.illtxtr"
#endif
    ));

	engine->m_materialManager->getResource(engine->m_materialManager->getIdForLoadArgs(
#if CURR_OS == OS_IOS
        illIOs::getPathForResource("FighterSkin", "illmat")
#else
        "assets/meshes/Hangar/bullet.illmat"
#endif
    ));

    for(int i = 0; i < 6; i++) {
        m_rendererBackend->m_skyBoxTextures[i] = m_skyTextures[i].get();
    }

    m_player = new Turret(m_engine, &m_entityManager, m_collisionScene, m_graphicsScene,
        createTransform(glm::vec3(1000.0f)));

    m_levelSpawner = new HackathonLevelSpawner(m_engine, &m_entityManager, m_collisionScene, m_graphicsScene, m_player);

    //spawn some test jets
    /*new Fighter(m_engine, &m_entityManager, m_collisionScene, m_graphicsScene,
        createTransform(glm::vec3(1000.0f + 100.0f, 1000.0f, 1000.0f)));

    new Fighter(m_engine, &m_entityManager, m_collisionScene, m_graphicsScene,
        createTransform(glm::vec3(1000.0f - 100.0f, 1000.0f, 1000.0f)));

    new Fighter(m_engine, &m_entityManager, m_collisionScene, m_graphicsScene,
        createTransform(glm::vec3(1000.0f, 1000.0f + 100.0f, 1000.0f)));

    new Fighter(m_engine, &m_entityManager, m_collisionScene, m_graphicsScene,
        createTransform(glm::vec3(1000.0f, 1000.0f - 100.0f, 1000.0f)));

    new Fighter(m_engine, &m_entityManager, m_collisionScene, m_graphicsScene,
        createTransform(glm::vec3(1000.0f, 1000.0f, 1000.0f + 100.0f)));

    new Fighter(m_engine, &m_entityManager, m_collisionScene, m_graphicsScene,
        createTransform(glm::vec3(1000.0f, 1000.0f, 1000.0f - 100.0f)));*/
}

SinglePlayerController::~SinglePlayerController() {
}

void SinglePlayerController::update(float seconds) {
    LOG_DEBUG("UPDATE Single player controller");
    m_entityManager.beginUpdate(seconds);

    m_entityManager.update(seconds);

    m_entityManager.endUpdate(seconds);
}

void SinglePlayerController::updateSound(float seconds) {
}

void SinglePlayerController::render() {
    illGraphics::Camera camera;

    camera.setPerspectiveTransform(m_player->getCollisionNode()->getTransform(),
        m_engine->m_window->getAspectRatio(),
        illGraphics::DEFAULT_FOV, illGraphics::DEFAULT_NEAR, illGraphics::DEFAULT_FAR);

    camera.setViewport(glm::ivec2(0, 0), vec2cast<unsigned int, int>(m_engine->m_window->getResolution()));

	m_graphicsScene->setupFrame();
    m_graphicsScene->render(camera);
}
}
