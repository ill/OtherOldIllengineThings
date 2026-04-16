#include "PhysicsConvexMesh.h"

#include "../../FileSystem/FileSystem.h"
#include "../../FileSystem/File.h"
#include "../PhysXFileInputStream.h"

namespace illPhysX {
void PhysicsConvexMesh::unload() {
    if(m_state == RES_LOADING) {
        LOG_FATAL_ERROR("Attempting to unload convex mesh while it's loading");
    }

    if(m_state == RES_UNINITIALIZED || m_state == RES_UNLOADED) {
        return;
    }

    m_convexMesh->release();
    m_convexMesh = NULL;

    m_state = RES_UNLOADED;
}

void PhysicsConvexMesh::reload(PhysXApi * backend) {
    unload();

    illFileSystem::File * openFile = illFileSystem::fileSystem->openRead(m_loadArgs.c_str());

    loadInternalForStream(PhysXFileInputStream(openFile), backend);
}
    
void PhysicsConvexMesh::loadInternalForStream(physx::PxInputStream& fileInputStream, PhysXApi * backend) {
    m_loader = backend;
    
    m_convexMesh = m_loader->getPhysics()->createConvexMesh(fileInputStream);

    m_state = RES_LOADED;
}
}