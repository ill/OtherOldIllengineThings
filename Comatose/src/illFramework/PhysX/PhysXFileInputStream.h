#ifndef ILL_PHYSX_FILE_INPUT_STREAM_H_
#define ILL_PHYSX_FILE_INPUT_STREAM_H_

#include <common/PxIO.h>

namespace illFileSystem {
class File;
}

namespace illPhysX {
class PhysXFileInputStream : public physx::PxInputStream {
public:
    PhysXFileInputStream(illFileSystem::File * file);
    virtual ~PhysXFileInputStream() {}

    virtual physx::PxU32 read(void * dest, physx::PxU32 count);

private:
    illFileSystem::File * m_file;
};
}

#endif