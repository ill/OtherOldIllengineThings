#ifndef ILL_LIGHT_NODE_H_
#define ILL_LIGHT_NODE_H_

#include <cassert>
#include "GraphicsNode.h"
#include "../../illFrameWork/Graphics/Objects/Light.h"
#include "../../illFrameWork/Util/RefCountPtr.h"

namespace illGraphics {
class LightNode : public GraphicsNode {
public:
    inline LightNode(const glm::mat4& transform, const Box<>& boundingVol)
        : GraphicsNode(transform, boundingVol, Type::LIGHT)
    {}

    virtual ~LightNode() {}

    virtual void render(RenderQueues& renderQueues);

    RefCountPtr<illGraphics::LightBase> m_light;
};
}

#endif
