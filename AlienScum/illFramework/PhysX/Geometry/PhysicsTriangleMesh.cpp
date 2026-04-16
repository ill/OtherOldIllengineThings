#include "PhysicsTriangleMesh.h"

#include "../../FileSystem/FileSystem.h"
#include "../../FileSystem/File.h"
#include "../PhysXFileInputStream.h"

namespace illPhysX {
void PhysicsTriangleMesh::unload() {
    if(m_state == RES_LOADING) {
        LOG_FATAL_ERROR("Attempting to unload triangle mesh while it's loading");
    }

    if(m_state == RES_UNINITIALIZED || m_state == RES_UNLOADED) {
        return;
    }

    m_triangleMesh->release();
    m_triangleMesh = NULL;

    m_state = RES_UNLOADED;
}

void PhysicsTriangleMesh::reload(PhysXApi * backend) {
    unload();

    illFileSystem::File * openFile = illFileSystem::fileSystem->openRead(m_loadArgs.c_str());

    loadInternalForStream(PhysXFileInputStream(openFile), backend);
}
    
void PhysicsTriangleMesh::loadInternalForStream(physx::PxInputStream& fileInputStream, PhysXApi * backend) {
    m_loader = backend;

    m_triangleMesh = m_loader->getPhysics()->createTriangleMesh(fileInputStream);

    m_state = RES_LOADED;
}
}