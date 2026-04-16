#include "Entity.h"
#include "EntityManager.h"

namespace asGame {
Entity::Entity(Engine * engine, EntityManager * entityManager, bool addBeginUpdate, bool addUpdate, bool addEndUpdate)
    : m_entityManager(entityManager),
    m_engine(engine),
    m_isDestroyed(false)
{
    m_sharedPointer = RefCountPtr<Entity>(this);
    m_entityManager->addEntity(this, addBeginUpdate, addUpdate, addEndUpdate);
}

Entity::~Entity() {
    //m_entityManager->removeEntity(this);
}

void Entity::addBeginUpdate(bool nextUpdate) {
    m_entityManager->addBeginUpdate(this, nextUpdate);
}

void Entity::addUpdate(bool nextUpdate) {
    m_entityManager->addUpdate(this, nextUpdate);
}

void Entity::endUpdate(bool nextUpdate) {
    m_entityManager->addEndUpdate(this, nextUpdate);
}

void Entity::destroy() {
    m_entityManager->destroyEntity(this);
}
}
