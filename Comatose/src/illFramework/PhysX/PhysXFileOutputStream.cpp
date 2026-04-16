#include <cassert>
#include "PhysXFileOutputStream.h"
#include "../FileSystem/File.h"

namespace illPhysX {
PhysXFileOutputStream::PhysXFileOutputStream(illFileSystem::File * file)
    : m_file(file)
{
    assert(file->getState() == illFileSystem::File::State::ST_WRITE 
        || file->getState() == illFileSystem::File::State::ST_APPEND);
}

physx::PxU32 PhysXFileOutputStream::write(const void * src, physx::PxU32 count) {
    return (physx::PxU32) m_file->write(src, (size_t) count);
}
}