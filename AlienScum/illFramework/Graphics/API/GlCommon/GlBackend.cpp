#include <glm/gtc/type_ptr.hpp>
#include "glUtil.h"

#include "../../../Logging/logging.h"
#include "glLogging.h"

#include "GlBackend.h"

#include "../../Objects/Camera/Camera.h"
#include "../../Objects/BitmapFont.h"

namespace illGraphics {

void GlBackend::initialize() {
#if CURR_OS == OS_WIN
    glewExperimental = true;      //TODO: remove this once GLEW stops being retarded after an update
    if(glewInit() != GLEW_OK) {
        LOG_FATAL_ERROR("Glew failed to initialize");
    }
#elif CURR_OS == OS_ANDROID
#endif
}

void GlBackend::uninitialize() {
    //m_fontShader.unload();
    //delete m_debugShaderLoader;

    //TODO: figure out how to clean up GLEW
    
    //glewDes
}

void GlBackend::beginFrame() {
    //glBindFramebuffer(GL_FRAMEBUFFER, 0);     //TODO: on ios, the correct default Frame buffer isn't 0, retreive the fb on startup and set it to that
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}

void GlBackend::endFrame() {
    //TODO: figure this out later, for now the SDL Window flips the buffer
}

//TODO: the font rendering code will need some considerable rewrites
//void GlRenderer::beginFontRender(const illGraphics::BitmapFont &font) {
//    GLint program = getProgram(m_fontShader);
//    glUseProgram(getProgram(m_fontShader));
//
//    //position
//    /*{
//        GLint pos = getProgramAttribLocation(m_currentShaderProgram, "position");
//        glVertexAttribPointer(pos, 3, GL_FLOAT, GL_FALSE, (GLsizei) font.getMesh().m_meshFrontendData->getVertexSize(), (char *)NULL + font.getMesh().m_meshFrontendData->getPositionOffset());
//        enableVertexAttribArray(pos);
//    }*/
//}
//
//void GlRenderer::renderCharacter(const illGraphics::Camera& camera, const glm::mat4& transform, const illGraphics::BitmapFont &font, unsigned char character) {
//    //TODO: assert that beginFontRender was called earlier and nothing else modified the state
//
//    //model view projection
//    /*{
//        GLint mvp = getProgramUniformLocation(m_currentShaderProgram, "modelViewProjectionMatrix");
//        glUniformMatrix4fv(mvp, 1, false, glm::value_ptr(camera.getCanonical() * transform));
//    }*/
//}

}
