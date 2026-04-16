#ifndef ILL_PHYSICS_MATERIAL_H_
#define ILL_PHYSICS_MATERIAL_H_

#include <string>
#include "../../Util/ResourceBase.h"
#include "../../Util/ResourceManager.h"

#include "../PhysXApi.h"

namespace illPhysX {
class PhysicsMaterial : public ResourceBase<PhysXApi> {
public:
    PhysicsMaterial()
        : ResourceBase(),
        m_material(NULL)
    {}

    virtual ~PhysicsMaterial() {
        unload();
    }

    virtual void unload();
    virtual void reload(PhysXApi * backend);
    
    inline physx::PxMaterial * getMaterial() const {
        return m_material;
    }

    inline const std::string& getName() const {
        return m_name;
    }

    inline const std::string& getImpact() const {
        return m_name;
    }

private:
    std::string m_name;
    std::string m_impact;

    physx::PxMaterial * m_material; 
};

typedef ResourceManager<PhysicsMaterial, PhysXApi> PhysicsMaterialManager;
}

#endif