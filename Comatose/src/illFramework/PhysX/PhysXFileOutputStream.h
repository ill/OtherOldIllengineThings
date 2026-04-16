#ifndef ILL_PHYSX_FILE_OUTPUT_STREAM_H_
#define ILL_PHYSX_FILE_OUTPUT_STREAM_H_

#include <common/PxIO.h>

namespace illFileSystem {
class File;
}

namespace illPhysX {
class PhysXFileOutputStream : public physx::PxOutputStream {
public:
    PhysXFileOutputStream(illFileSystem::File * file);
    virtual ~PhysXFileOutputStream() {}

    virtual physx::PxU32 write(const void * src, physx::PxU32 count);

private:
    illFileSystem::File * m_file;
};
}

#endif