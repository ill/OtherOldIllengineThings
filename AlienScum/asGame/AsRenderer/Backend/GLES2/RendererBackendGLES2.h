#ifndef ILL_RENDERER_BACKEND_GLES2_H_
#define ILL_RENDERER_BACKEND_GLES2_H_

#include <unordered_map>
#include <vector>

#include "../../illFrameWork/Graphics/API/GlCommon/glInclude.h"

#include "../RendererBackend.h"
#include "../../illFrameWork/Graphics/API/GlCommon/GlBackend.h"

#include "../../illFrameWork/Graphics/Objects/Material/ShaderProgram.h"
#include "../../illFrameWork/Graphics/Objects/Model/Mesh.h"

namespace illGraphics {

//TODO: there's quite a bit of code in here that is shareable between different renderer types, I'll probably redesign all of this a bit later

class RendererBackendGLES2 : public RendererBackend {
public:
    RendererBackendGLES2(GlBackend * glBackend)
        : RendererBackend(glBackend)
    {}

    virtual ~RendererBackendGLES2() {}

    virtual void renderDebugBuffer(const DebugBuffer& debugBuffer, const illGraphics::Camera& camera, bool depthTest = 0);

    virtual void initialize(illGraphics::ShaderProgramManager * shaderProgramManager);
    virtual void uninitialize();

    virtual void setupFrame();
    virtual void setupViewport(const illGraphics::Camera& camera);

    virtual void renderSkyBox(const illGraphics::Camera& camera);
    virtual void depthPass(illGraphics::RenderQueues& renderQueues, const illGraphics::Camera& camera);
    virtual void render(illGraphics::RenderQueues& renderQueues, const illGraphics::Camera& camera);

private:
};

}

#endif
