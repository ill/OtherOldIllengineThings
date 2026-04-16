#include "glInclude.h"
#include "GlBackend.h"
#include "glLogging.h"
#include "../../../Math/MeshData.h"

namespace illGraphics {
inline GLenum getUsage(Mesh::Usage usage) {
    switch(usage) {
    case Mesh::Usage::MODIFY_ONCE_USE_FEW:
        return GL_STREAM_DRAW;
    case Mesh::Usage::MODIFY_ONCE_USE_MANY:
        return GL_STATIC_DRAW;
    case Mesh::Usage::MODIFY_MANY_USE_MANY:
        return GL_DYNAMIC_DRAW;
    default:
        LOG_FATAL_ERROR("Invalid mesh usage specified");
        return GL_INVALID_ENUM;
    }
}

void GlBackend::loadMesh(void** meshBackendData, const MeshData<>& meshFrontendData, Mesh::Usage vertexBufferUsage, Mesh::Usage indexBufferUsage) {
    if(!*meshBackendData) {    
        *meshBackendData = new GLuint[2];    
        glGenBuffers(2, (GLuint *)(*meshBackendData));
    }
   
    glBindBuffer(GL_ARRAY_BUFFER, *((GLuint *)(*meshBackendData) + 0));
    glBufferData(GL_ARRAY_BUFFER, meshFrontendData.getNumVert() * meshFrontendData.getVertexSize(), meshFrontendData.getData(), getUsage(vertexBufferUsage));
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, *((GLuint *)(*meshBackendData) + 1));
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, meshFrontendData.getNumInd() * sizeof(uint16_t), meshFrontendData.getIndices(), getUsage(indexBufferUsage));
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    ERROR_CHECK_OPENGL;
}

void GlBackend::unloadMesh(void** meshBackendData) {
    glDeleteBuffers(2, (GLuint *)(*meshBackendData));
    delete[] (GLuint *)(*meshBackendData);
    *meshBackendData = NULL;

    ERROR_CHECK_OPENGL;
}

}
