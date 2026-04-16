#ifndef COMA_OBJECT_DATA_H_
#define COMA_OBJECT_DATA_H_

#include "../../../illFramework/Util/ResourceBase.h"
#include "../../../illFramework/Util/ResourceManager.h"
#include "../../../illFramework/Util/VoidType.h"
#include "../../../illFramework/Util/Array.h"
#include "../../../illFramework/Math/RandomBuckets.h"

#include "ObjectInfo.h"

#include "../../Engine.h"

namespace Coma {
class ObjectData : public ResourceBase<Engine> {
public:
    struct EntityInfo {
        enum class Type {
            MESH,
            PHYSICS,
            RANDOM_INTERSECT,

            POINT_LIGHT,
            SPOT_LIGHT,
            VOLUME_LIGHT,

            OBJECT_SLOT,
            DOOR_SLOT
        };

        Type m_type;

    protected:
        EntityInfo(Type type)
            : m_type(type)
        {}
    };

    ObjectData()
        : ResourceBase()
    {}

    virtual ~ObjectData() {
        unload();
    }

    virtual void unload();
    virtual void reload(Engine * loader);

    /**
    Just a static mesh
    */
    struct MeshEntity : public EntityInfo {
        MeshEntity()
            : EntityInfo(Type::MESH)
        {}

        glm::mat4 m_transform;

        int m_meshId;
        Array<int> m_materialIds;
    };

    /**
    Static collision geometry
    */
    struct PhysicsEntity : public EntityInfo {
        PhysicsEntity()
            : EntityInfo(Type::PHYSICS)
        {}

        glm::mat4 m_transform;

        int m_physicsId;
        Array<int> m_materialIds;
    };

    /**
    Static intersection geometry for the random level generator so it knows an object can't go somewhere
    */
    struct IntersectEntity : public EntityInfo {
        IntersectEntity()
            : EntityInfo(Type::RANDOM_INTERSECT)
        {}

        glm::mat4 m_transform;

        int m_physicsId;
    };

    /**
    Door slot for random level generation
    */
    struct DoorSlotEntity : public EntityInfo {
        DoorSlotEntity()
            : EntityInfo(Type::DOOR_SLOT)
        {}

        glm::mat4 m_transform;

        //map of door size name to door name to door geometry
        std::map<std::string, std::map<std::string, ObjectInfo>> m_doorData;
    };

    /**
    Object slot for random level generation
    */
    struct ObjectSlotEntity : public EntityInfo {
        ObjectSlotEntity()
            : EntityInfo(Type::OBJECT_SLOT)
        {}

        glm::mat4 m_transform;
        
        ObjectInfo m_objectInfo;        
    };

    struct RandomObjectLookup {
        std::map<int, std::vector<size_t>> m_similarityLookup;
        std::map<int, std::vector<size_t>> m_symmetryLookup;
    };

    inline const Array<EntityInfo *>& getEntities() const {
        return m_entities;
    }

    inline const RandomObjectLookup& getObjectLookup() const {
        return m_objectLookup;
    }

    inline const RandomObjectLookup& getDoorLookup() const {
        return m_doorLookup;
    }

    inline const std::map<std::string, RandomObjectLookup>& getGridAlignedDoorLookup() const {
        return m_gridAlignedDoorLookup;
    }

    inline const RandomBuckets<>& getDoors() const {
        return m_doors;
    }

    inline const int getImportance() const {
        return m_importance;
    }

private:
    Array<EntityInfo *> m_entities;

    RandomObjectLookup m_objectLookup;
    RandomObjectLookup m_doorLookup;

    //map of grid align size to grid aligned door lookup
    std::map<std::string, RandomObjectLookup> m_gridAlignedDoorLookup;

    RandomBuckets<> m_doors;

    int m_importance;
};

typedef ResourceManager<ObjectData, Engine> ObjectDataManager;
}

#endif