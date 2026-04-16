#ifndef ILL_OBJECT_INFO_H_
#define ILL_OBJECT_INFO_H_

namespace Coma {
struct ObjectInfo {
    enum class ObjectType {
        OBJ_DEF,
        OBJ_DAT
    };

    int m_objectIndex;
    ObjectType m_objectType;
};
}

#endif