#ifndef COMA_ENTITY_H_
#define COMA_ENTITY_H_

#include "Updateable.h"
#include "../../../illFramework/Util/RefCountPtr.h"
#include "../../Engine.h"

namespace asGame {
class EntityManager;

class Entity : public Updateable {
public:
    typedef size_t EntityId;

    virtual ~Entity();

    /**
    Code that runs at the beginning of a world update before the physics are updated.
    */
    virtual void beginUpdate(float seconds) {}

    /**
    Code that runs during a world update.  Physics are also updated during this step.
    */
    virtual void update(float seconds) {}

    /**
    Code that runs at the end of a world update.
    This is after physics are updated and before the graphics and sound are rendered.
    */
    virtual void endUpdate(float seconds) {}
    
    /**
    Adds this entity to the list of entities whose beginUpdate() method will run during the next world beginUpdate().
    This has to be done every step.
    */
    void addBeginUpdate(bool nextUpdate = true);

    /**
    Adds this entity to the list of entities whose update() method will run during the next world update().
    */
    void addUpdate(bool nextUpdate = true);

    /**
    Adds this entity to the list of entities whose endUpdate() method will run during the next world endUpdate().
    */
    void endUpdate(bool nextUpdate = true);

    void destroy();

    inline bool isDestroyed() const {
        return m_isDestroyed;
    }

    inline RefCountPtr<Entity> getRefCountPtr() const {
        return m_sharedPointer;
    }

    inline size_t getEntityId() const {
        return m_entityId;
    }
    
    inline EntityManager * getEntityManager() const {
        return m_entityManager;
    }

    inline Engine * getEngine() const {
        return m_engine;
    }

	virtual bool isFighterJet()
	{
		return false;
	}

protected:
    /**
    Creates the entity.
    */
    Entity(Engine * engine, EntityManager * entityManager, bool addBeginUpdate = false, bool addUpdate = false, bool addEndUpdate = false);
    
private:
    void finishDestroy();
    bool m_isDestroyed;

    Engine * m_engine;
    EntityManager * m_entityManager;
    size_t m_entityId;
    RefCountPtr<Entity> m_sharedPointer;

friend EntityManager;
};
}

#endif
