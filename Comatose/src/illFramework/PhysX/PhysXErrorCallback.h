#ifndef ILL_PHYSX_ERROR_CALLBACK_H_
#define ILL_PHYSX_ERROR_CALLBACK_H_

#include <foundation/PxErrorCallback.h>

namespace illPhysX {
class PhysXErrorCallback : public physx::PxErrorCallback {
public:
    virtual ~PhysXErrorCallback() {}

    virtual void reportError(physx::PxErrorCode::Enum code, const char *  message, const char *  file, int line);
};
}

#endif