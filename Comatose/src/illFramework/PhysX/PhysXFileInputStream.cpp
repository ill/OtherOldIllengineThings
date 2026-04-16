#include <cassert>
#include "PhysXFileInputStream.h"
#include "../FileSystem/File.h"

namespace illPhysX {
PhysXFileInputStream::PhysXFileInputStream(illFileSystem::File * file)
    : m_file(file)
{
    assert(file->getState() == illFileSystem::File::State::ST_READ);
}

physx::PxU32 PhysXFileInputStream::read(void * dest, physx::PxU32 count) {
    return (physx::PxU32) m_file->read(dest, (size_t) count);
}
}