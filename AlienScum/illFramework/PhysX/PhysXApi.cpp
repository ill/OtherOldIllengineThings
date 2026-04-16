#include <thread>
#include "PhysXApi.h"
#include "../Logging/logging.h"

namespace illPhysX {
void PhysXApi::init() {
    if(m_state == State::INITIALIZED) {
        return;
    }

    m_foundation = PxCreateFoundation(PX_PHYSICS_VERSION, m_allocator, m_errorCallback);

    if(!m_foundation) {
        LOG_FATAL_ERROR("Failed to initialize PhysX Foundation");
    }

    //TODO: profile zone manager for profiling mode?

    m_physics = PxCreateBasePhysics(PX_PHYSICS_VERSION, *m_foundation, physx::PxTolerancesScale());

    if(!m_physics) {
        LOG_FATAL_ERROR("Failed to initialize PhysX Physics object");
    }

    m_cpuDispatcher = physx::PxDefaultCpuDispatcherCreate((physx::PxU32) std::thread::hardware_concurrency());

    if(!m_cpuDispatcher) {
        LOG_FATAL_ERROR("Failed to create default PhysX CPU dispatcher");
    }

    m_cooking = PxCreateCooking(PX_PHYSICS_VERSION, *m_foundation, physx::PxCookingParams());

    if (!m_cooking) {
        LOG_FATAL_ERROR("Failed to create PhysX Cooking");
    }

    m_defaultMaterial = m_physics->createMaterial(0.5f, 0.5f, 0.1f);

    if(!m_defaultMaterial) {
        LOG_FATAL_ERROR("Failed to create PhysX Default Material");
    }

    //TODO: CUDA?

    //TODO: use height fields by initializing the component?

    //set up the default collision shader
    //at least 1 bit should match in either actor's mask
    physx::PxSetFilterOps(physx::PxFilterOp::PX_FILTEROP_OR, physx::PxFilterOp::PX_FILTEROP_OR, physx::PxFilterOp::PX_FILTEROP_SWAP_AND);
    physx::PxSetFilterBool(true);
    physx::PxGetFilterConstants(physx::PxGroupsMask(), physx::PxGroupsMask());
    
    m_state = State::INITIALIZED;
}

void PhysXApi::uninit() {
    if(m_state == State::UNINITIALIZED) {
        return;
    }

    m_physics->release();
    m_foundation->release();
}
}