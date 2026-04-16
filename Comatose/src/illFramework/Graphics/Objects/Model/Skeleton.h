#ifndef ILL_SKELETON_H__
#define ILL_SKELETON_H__

#include <glm/glm.hpp>
#include <unordered_map>
#include <vector>
#include <string>
#include "../../../Util/ResourceBase.h"
#include "../../../Util/ResourceManager.h"
#include "../../../Util/Array.h"
#include "../../../Logging/logging.h"

namespace illGraphics {

class GraphicsBackend;

//TODO: put this together right, at the moment it's just quickly thrown together

class Skeleton : public ResourceBase<GraphicsBackend> { //TODO: RendererBackend not needed for this, figure out how to write the templates to not require a loader
public:
	struct Bone {
        glm::mat4 m_relativeTransform;  //the transform relative to the parent in the bind pose
        glm::mat4 m_offsetTransform;    //the inverse of the full transform in the bind pose
    };

    struct BoneHeirarchy {
        unsigned int m_boneIndex;

        ~BoneHeirarchy() {
            //recursively destroy children
            for(std::vector<BoneHeirarchy *>::iterator iter = m_children.begin(); iter != m_children.end(); iter++) {
                delete *iter;
            }
        }

        BoneHeirarchy * m_parent;
        std::vector<BoneHeirarchy *> m_children;
    };

    Skeleton()
        : ResourceBase(),
        m_heirarchy(NULL)
    {}

    virtual ~Skeleton() {
        unload();
    }

    virtual void unload();
    virtual void reload(GraphicsBackend * backend);

    inline size_t getNumBones() const {
		return m_bones.size();
    }

    inline const Bone& getBone(unsigned int boneIndex) const {
        return m_bones[boneIndex];
    }
	
    inline const BoneHeirarchy* getRootBoneNode() const {
        return m_heirarchy;
    }

private:
	Array<Bone> m_bones;	
    BoneHeirarchy * m_heirarchy;
};

typedef ResourceManager<Skeleton, GraphicsBackend> SkeletonManager;

}

#endif
