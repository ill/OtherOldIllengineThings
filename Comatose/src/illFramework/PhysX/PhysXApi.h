#ifndef ILL_PHYSX_API_H_
#define ILL_PHYSX_API_H_

#include <PxPhysicsAPI.h>
#include "PhysXErrorCallback.h"

namespace illPhysX {
class PhysXApi {
public:
    enum class State {
        UNINITIALIZED,
        INITIALIZED
    };

    PhysXApi()
        : m_foundation(NULL),
        m_physics(NULL),
        m_state(State::UNINITIALIZED)
    {}

    ~PhysXApi() {
        uninit();
    }

    void init();
    void uninit();

    inline State getState() const {
        return m_state;
    }

    inline const physx::PxErrorCallback * getErrorCallback() const {
        return &m_errorCallback;
    }

    inline const physx::PxAllocatorCallback * getAllocator() const {
        return &m_allocator;
    }

    inline physx::PxFoundation * getFoundation() const {
        return m_foundation;
    }

    inline physx::PxPhysics * getPhysics() const {
        return m_physics;
    }

    inline physx::PxCooking * getCooking() const {
        return m_cooking;
    }

    inline physx::pxtask::CpuDispatcher * getCpuDispatcher() const {
        return m_cpuDispatcher;
    }

    inline physx::PxMaterial * getDefaultMaterial() const {
        return m_defaultMaterial;
    }

private:
    State m_state;

    PhysXErrorCallback m_errorCallback;
    physx::PxDefaultAllocator m_allocator;

    physx::PxFoundation * m_foundation;
    physx::PxPhysics * m_physics;
    physx::PxCooking * m_cooking;

    physx::PxMaterial * m_defaultMaterial;

    physx::pxtask::CpuDispatcher * m_cpuDispatcher;
};
}

#endif