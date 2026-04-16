#ifndef COMA_THEME_H_
#define COMA_THEME_H_

#include "../../../illFramework/Math/RandomBuckets.h"
#include "../../../illFramework/Util/ResourceBase.h"
#include "../../../illFramework/Util/ResourceManager.h"
#include "../../Engine.h"

#include "ObjectDefinition.h"

#include <map>

namespace Coma {
class Theme : public ResourceBase<Engine> {
public:
    Theme()
        : ResourceBase()
    {}

    virtual ~Theme() {
        unload();
    }

    virtual void unload();
    virtual void reload(Engine * loader);

    inline const std::string& getName() const {
        return m_name;
    }

private:
    std::string m_name;

    int m_objectDefinitionIndex;
    RefCountPtr<ObjectDefinition> m_objectDefinition;

    //map of door size name to rooms to spawn
    std::map<std::string, RandomBuckets<>> m_doorSizeMap; 
};

typedef ResourceManager<Theme, Engine> ThemeManager;
}

#endif