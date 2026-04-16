#include <cstring>

#include "glInclude.h"

#include "GlBackend.h"
#include "../../Objects/Material/Shader.h"

#include "glLogging.h"
#include "../../graphicsLogging.h"

#include "../../../FileSystem/FileSystem.h"
#include "../../../FileSystem/File.h"

inline GLenum getShaderType(illGraphics::Shader::Type shaderType) {
    switch(shaderType) {
    case illGraphics::Shader::Type::FRAGMENT:
        return GL_FRAGMENT_SHADER;
    /*TODO: macros to test if we're on windows: case illGraphics::Shader::Type::GEOMETRY:
        return GL_GEOMETRY_SHADER;*/
    case illGraphics::Shader::Type::VERTEX:
        return GL_VERTEX_SHADER;
    default:
        LOG_FATAL_ERROR("Invalid Shader Type");
        return GL_INVALID_ENUM;
    }
}

namespace illGraphics {

void GlBackend::loadShader(void ** shaderData, const char * path, illGraphics::Shader::Type shaderType, const char * defines) {    
    //////////////////////////////////
    //declare stuff
    GLint status; //status of shader
    GLchar * programTextBuffer;
    GLint programTextBufferLength;

    illFileSystem::File * openFile = illFileSystem::fileSystem->openRead(path);
    programTextBufferLength = (GLint) openFile->getSize();

    programTextBuffer = new GLchar[programTextBufferLength];

    openFile->read(programTextBuffer, programTextBufferLength);

    delete openFile;

    ///////////////////////////////////////////
    //create the shader
    const GLchar * programTexts[2] = {defines, programTextBuffer};
    const GLint programLengths[2] = {(GLint) strlen(defines), (GLint) programTextBufferLength};
    
    GLuint shader = glCreateShader(getShaderType(shaderType));   
    glShaderSource(shader, 2, programTexts, programLengths);
    
    glCompileShader(shader);
    delete[] programTextBuffer;
    
    ///////////////////////////////////////////
    //print info log
#if ENABLE_LOG_DEBUG_GRAPHICS && !defined(NDEBUG)
    GLint infologLength = 0;
    GLint charsWritten = 0;
    GLchar *infoLog;

    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &infologLength);

    if (infologLength > 0) {
        infoLog = new GLchar[infologLength];

        if (infoLog == NULL) {
            LOG_FATAL_ERROR("Could not allocate Shader InfoLog buffer");
        }

        glGetShaderInfoLog(shader, infologLength, &charsWritten, infoLog);
        
        LOG_INFO("Shader Log: %s ", path);
        illLogging::logger->printMessage(illLogging::LogDestination::MessageLevel::MT_INFO, infoLog);

        delete[] infoLog;
    }
#endif

    ///////////////////////////////////////////
    //check status
    glGetShaderiv(shader, GL_COMPILE_STATUS, &status);

    if (!status) {
        LOG_FATAL_ERROR("Error compiling shader: %s", path);
    }

    ERROR_CHECK_OPENGL;

    *shaderData = new GLuint;
    memcpy(*shaderData, &shader, sizeof(GLuint));
}

void GlBackend::unloadShader(void ** shaderData) {
    glDeleteShader(*(GLuint *)(*shaderData));
    delete (GLuint *) *shaderData;
    *shaderData = NULL;

    ERROR_CHECK_OPENGL;
}

}
