#ifndef COMA_OBJECT_DEFINITION_H_
#define COMA_OBJECT_DEFINITION_H_

#include "../../../illFramework/Math/RandomBuckets.h"
#include "../../../illFramework/Util/ResourceBase.h"
#include "../../../illFramework/Util/ResourceManager.h"
#include "ObjectData.h"
#include "ObjectInfo.h"

namespace Coma {
class ObjectDefinition : public ResourceBase<Engine> {
public:
    ObjectDefinition()
        : ResourceBase()
    {}

    virtual ~ObjectDefinition() {
        unload();
    }

    virtual void unload();
    virtual void reload(Engine * loader);

    inline const std::string& getName() const {
        return m_name;
    }

    inline bool getForceChoose() const {
        return m_forceChoose;
    }

    const std::vector<ObjectInfo>& getObjects() const {
        return m_objects;
    }

    const RandomBuckets<>& getObjectBuckets() const {
        return m_objectBuckets;
    }

private:
    bool m_forceChoose;
    std::string m_name;
    std::vector<ObjectInfo> m_objects;
    RandomBuckets<> m_objectBuckets;
};

typedef ResourceManager<ObjectDefinition, Engine> ObjectDefinitionManager;
}

#endif