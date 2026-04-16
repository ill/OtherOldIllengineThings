#ifndef AS_SINGLE_PLAYER_CONTROLLER_H_
#define AS_SINGLE_PLAYER_CONTROLLER_H_

#include "../../GameControllerBase.h"
#include "../../../illFrameWork/Graphics/Objects/Material/Texture.h"
#include "../Entities/EntityManager.h"
#include "../Entities/Game/Turret.h"

namespace illGraphics {
class RendererBackend;
class GraphicsScene;
}

namespace illCollision {
class CollisionScene;
}

namespace asGame {
struct Engine;

class EntityManager;
class LevelSpawnerBase;

class SinglePlayerController : public GameControllerBase {
public:
    SinglePlayerController(Engine * engine);

    virtual ~SinglePlayerController();

    void update(float seconds);

    void updateSound(float seconds);

    void render();

private:

    Engine * m_engine;
    EntityManager m_entityManager;
    illGraphics::RendererBackend * m_rendererBackend;
    illGraphics::GraphicsScene * m_graphicsScene;
    illCollision::CollisionScene * m_collisionScene;
    
    Turret * m_player;
    LevelSpawnerBase * m_levelSpawner;

    RefCountPtr<illGraphics::Texture> m_skyTextures[6];
};
}

#endif
