#ifndef AS_ENTITY_MANAGER_H_
#define AS_ENTITY_MANAGER_H_

#include <vector>

#include "Entity.h"
#include "../../../illFramework/Util/Pool.h"

namespace asGame {
class EntityManager {
public:
    EntityManager();
    ~EntityManager();

    void beginUpdate(float seconds);
    void update(float seconds);
    void endUpdate(float seconds);

    inline Entity * getEntityForId(size_t entityId) {
        return m_entities.get(entityId);
    }

	inline Pool<size_t, Entity *> getEntityPool() {
		return m_entities;
	}

private:
    enum class UpdateState {
        NOT_UPDATING,
        BEGIN_UPDATE,
        UPDATE,
        END_UPDATE
    } m_updateState;

    void addEntity(Entity * entity, bool beginUpdate, bool update, bool endUpdate);
    void destroyEntity(Entity * entity);
    void removeEntity(Entity * entity);

    void addBeginUpdate(Entity * entity, bool nextUpdate = true);
    void addUpdate(Entity * entity, bool nextUpdate = true);
    void addEndUpdate(Entity * entity, bool nextUpdate = true);

    Pool<size_t, Entity *> m_entities;

    bool m_currentUpdateList;

    struct UpdateList {
        /*UpdateList()
            : m_beginUpdate(250),
            m_update(250),
            m_endUpdate(250)
        {}*/

        std::vector<RefCountPtr<Entity>> m_beginUpdate;
        std::vector<RefCountPtr<Entity>> m_update;
        std::vector<RefCountPtr<Entity>> m_endUpdate;

        std::vector<RefCountPtr<Entity>> m_toDestroy;
    };

    UpdateList m_updateList[2];

friend Entity;
};
}

#endif
