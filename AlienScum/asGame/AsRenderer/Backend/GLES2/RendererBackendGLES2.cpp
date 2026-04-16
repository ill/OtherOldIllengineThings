#include <glm/gtc/type_ptr.hpp>

#include "RendererBackendGLES2.h"
#include "../../illFrameWork/Graphics/API/GlCommon/glLogging.h"
#include "../../illFrameWork/Graphics/API/GlCommon/glUtil.h"
#include "../../illFrameWork/Graphics/Objects/Camera/Camera.h"

#include "../../Frontend/StaticMeshNode.h"
#include "../../Frontend//LightNode.h"

//#define VERIFY_RENDER_STATE

inline GLenum getPrimitiveType(MeshData<>::PrimitiveGroup::Type type) {
    switch(type) {
    case MeshData<>::PrimitiveGroup::Type::LINES:
        return GL_LINES;
    case MeshData<>::PrimitiveGroup::Type::LINE_LOOP:
        return GL_LINE_LOOP;
    case MeshData<>::PrimitiveGroup::Type::POINTS:
        return GL_POINTS;
    case MeshData<>::PrimitiveGroup::Type::TRIANGLES:
        return GL_TRIANGLES;
    case MeshData<>::PrimitiveGroup::Type::TRIANGLE_FAN:
        return GL_TRIANGLE_FAN;
    case MeshData<>::PrimitiveGroup::Type::TRIANGLE_STRIP:
        return GL_TRIANGLE_STRIP;
    default:
        LOG_FATAL_ERROR("Unknown Primitive Type %u", type);
        return 0;
    }
}

namespace illGraphics {

void RendererBackendGLES2::initialize(illGraphics::ShaderProgramManager * shaderProgramManager) {
    RendererBackend::initialize(shaderProgramManager);
    
    m_state = State::INITIALIZED;
}

void RendererBackendGLES2::uninitialize() {
    if(m_state != State::INITIALIZED) {
        return;
    }

    RendererBackend::uninitialize();

    m_state = State::INITIALIZED;
}

void RendererBackendGLES2::setupFrame() {
    glDepthMask(GL_TRUE);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glStencilMask(0xff);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}

void RendererBackendGLES2::setupViewport(const illGraphics::Camera& camera) {
    glViewport(camera.getViewportCorner().x, camera.getViewportCorner().y, camera.getViewportDimensions().x, camera.getViewportDimensions().y);
}

void RendererBackendGLES2::renderSkyBox(const illGraphics::Camera& camera) {
    LOG_DEBUG("RENDERING SKYBOX");

    glDisable(GL_CULL_FACE);
    glDisable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);

    //TODO disable depth write

    GLuint prog = getProgram(*m_skyBoxProgram.get());

    glUseProgram(prog);

    glUniform3fv(getProgramUniformLocation(prog, "diffuseColor"), 1, glm::value_ptr(glm::vec3(1.0f)));

    //strip out the position offset from the camera so the sky is always drawn around the eye
    glm::mat4 mvp = camera.getProjection() * glm::affineInverse(setTransformPosition(camera.getTransform(), glm::vec3(0.0f)));

    /*LOG_DEBUG("CAM MVP\n%f, %f, %f, %f\n%f, %f, %f, %f\n%f, %f, %f, %f\n%f, %f, %f, %f",
        camera.getModelViewProjection()[0][0], camera.getModelViewProjection()[1][0], camera.getModelViewProjection()[2][0], camera.getModelViewProjection()[3][0],
        camera.getModelViewProjection()[0][1], camera.getModelViewProjection()[1][1], camera.getModelViewProjection()[2][1], camera.getModelViewProjection()[3][1],
        camera.getModelViewProjection()[0][2], camera.getModelViewProjection()[1][2], camera.getModelViewProjection()[2][2], camera.getModelViewProjection()[3][2],
        camera.getModelViewProjection()[0][3], camera.getModelViewProjection()[1][3], camera.getModelViewProjection()[2][3], camera.getModelViewProjection()[3][3]);

    glm::mat4 test = setTransformPosition(camera.getModelViewProjection(), glm::vec3(0.0f));

    LOG_DEBUG("CAM MVP STRIPPED\n%f, %f, %f, %f\n%f, %f, %f, %f\n%f, %f, %f, %f\n%f, %f, %f, %f",
        test[0][0], test[1][0], test[2][0], test[3][0],
        test[0][1], test[1][1], test[2][1], test[3][1],
        test[0][2], test[1][2], test[2][2], test[3][2],
        test[0][3], test[1][3], test[2][3], test[3][3]);*/


    glUniformMatrix4fv(getProgramUniformLocation(prog, "modelViewProjection"), 1, false, glm::value_ptr(mvp));

    GLint posAttrib = getProgramAttribLocation(prog, "positionIn");
    glEnableVertexAttribArray(posAttrib);

    GLint texCoordAttrib = getProgramAttribLocation(prog, "texCoordIn");
    glEnableVertexAttribArray(texCoordAttrib);

    glActiveTexture(GL_TEXTURE0);
    glUniform1i(getProgramUniformLocation(prog, "diffuseMap"), 0);

    //bind VBO
    {
        GLuint buffer = *((GLuint *) m_skyBoxMesh.getMeshBackendData() + 0);
        glBindBuffer(GL_ARRAY_BUFFER, buffer);
    }

    //bind IBO
    {
        GLuint buffer = *((GLuint *) m_skyBoxMesh.getMeshBackendData() + 1);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffer);
    }

    //setup positions
    glVertexAttribPointer(posAttrib, 3, GL_FLOAT, GL_FALSE,
        (GLsizei) m_skyBoxMesh.getMeshFrontentData()->getVertexSize(), (char *)NULL + m_skyBoxMesh.getMeshFrontentData()->getPositionOffset());

    //setup tex coords
    glVertexAttribPointer(texCoordAttrib, 2, GL_FLOAT, GL_FALSE,
        (GLsizei) m_skyBoxMesh.getMeshFrontentData()->getVertexSize(), (char *)NULL + m_skyBoxMesh.getMeshFrontentData()->getTexCoordOffset());

    //draw the different sides of the box
    GLuint startInd = 0;

    glBindTexture(GL_TEXTURE_2D, getTexture(*m_skyBoxTextures[(int)SkyboxTexture::FRONT]));

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, (char *)NULL);

    startInd += 6;

    glBindTexture(GL_TEXTURE_2D, getTexture(*m_skyBoxTextures[(int)SkyboxTexture::BACK]));
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, (char *)NULL + startInd * sizeof(uint16_t));

    startInd += 6;

    glBindTexture(GL_TEXTURE_2D, getTexture(*m_skyBoxTextures[(int)SkyboxTexture::RIGHT]));
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, (char *)NULL + startInd * sizeof(uint16_t));

    startInd += 6;

    glBindTexture(GL_TEXTURE_2D, getTexture(*m_skyBoxTextures[(int)SkyboxTexture::LEFT]));
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, (char *)NULL + startInd * sizeof(uint16_t));

    startInd += 6;

    glBindTexture(GL_TEXTURE_2D, getTexture(*m_skyBoxTextures[(int)SkyboxTexture::TOP]));
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, (char *)NULL + startInd * sizeof(uint16_t));

    startInd += 6;

    glBindTexture(GL_TEXTURE_2D, getTexture(*m_skyBoxTextures[(int)SkyboxTexture::BOTTOM]));
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, (char *)NULL + startInd * sizeof(uint16_t));

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void RendererBackendGLES2::depthPass(illGraphics::RenderQueues& renderQueues, const illGraphics::Camera& camera) {

    //prepare for depth passes

    //disable blend
//    glDisable(GL_BLEND);
//
//    //disable color mask
//    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
//
//    //enable depth func less
//    glEnable(GL_DEPTH_TEST);
//    glDepthFunc(GL_LESS);
//
//    //set up backface culling
//    glCullFace(GL_BACK);
//
//
//
//
//    //enable depth write
//    glDepthMask(GL_TRUE);
//
//    //this should be disabled, but the debug occlusion rendering shader will draw white to the debug texture
//    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
//
//    //enable backface culling
//    glEnable(GL_CULL_FACE);
//
//    //the unanimated solid meshes
//    for(auto shaderIter = renderQueues.m_depthPassSolidStaticMeshes.begin(); shaderIter != renderQueues.m_depthPassSolidStaticMeshes.end(); shaderIter++) {
//        const illGraphics::ShaderProgram * program = shaderIter->first;
//        auto& meshes = shaderIter->second;
//
//        GLuint prog = getProgram(*program);
//        glUseProgram(prog);
//
//        GLint posAttrib = getProgramAttribLocation(prog, "positionIn");
//        glEnableVertexAttribArray(posAttrib);
//
//        for(auto materialIter = meshes.begin(); materialIter != meshes.end(); materialIter++) {
//            const illGraphics::Material * material = materialIter->first;
//            auto meshes = materialIter->second;
//
//            //TODO: material specific states
//            //TODO: skinning attrib
//
//            for(auto meshIter = meshes.begin(); meshIter != meshes.end(); meshIter++) {
//                const illGraphics::Mesh * mesh = meshIter->first;
//                auto meshNodes = meshIter->second;
//
//                for(auto nodeIter = meshNodes.begin(); nodeIter !=  meshNodes.end(); nodeIter++) {
//                    auto& node = *nodeIter;
//
//                    //bind VBO
//                    {
//                        GLuint buffer = *((GLuint *) mesh->getMeshBackendData() + 0);
//                        glBindBuffer(GL_ARRAY_BUFFER, buffer);
//                    }
//
//                    //bind IBO
//                    {
//                        GLuint buffer = *((GLuint *) mesh->getMeshBackendData() + 1);
//                        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffer);
//                    }
//
//                    //setup positions
//                    glVertexAttribPointer(posAttrib, 3, GL_FLOAT, GL_FALSE, (GLsizei) mesh->getMeshFrontentData()->getVertexSize(), (char *)NULL + mesh->getMeshFrontentData()->getPositionOffset());
//
//                    //TODO: skinning
//
//                    glUniformMatrix4fv(getProgramUniformLocation(prog, "modelViewProjection"), 1, false, glm::value_ptr(camera.getModelViewProjection() * node.m_node->getTransform()));
//
//#ifdef VERIFY_RENDER_STATE
//                    /**
//                    Gbuffer FBO bound
//					MRT for normal, diffuse, specular is set
//
//					viewport dimensions set
//
//					blend disabled
//
//					depth test enabled
//					depth func less
//
//					stencil test disabled
//
//					cullface back
//					cullface on
//
//					depthmask true
//					colormask false
//
//					shader prog: depth pass for mesh
//
//					mesh VBO bound
//					mesh IBO bound
//					shader prog position attribute array enabled
//					mesh position attrib array data set
//
//					shader prog modelViewProjection set to transform
//                    */
//                    {
//                        GLboolean val;
//                        glGetBooleanv(GL_BLEND, &val);
//                        assert(val == GL_FALSE);
//                    }
//
//                    {
//                        GLboolean val;
//                        glGetBooleanv(GL_DEPTH_TEST, &val);
//                        assert(val == GL_TRUE);
//                    }
//
//                    {
//                        GLint val;
//                        glGetIntegerv(GL_DEPTH_FUNC, &val);
//                        assert(val == GL_LESS);
//                    }
//
//                    {
//                        GLboolean val;
//                        glGetBooleanv(GL_STENCIL_TEST, &val);
//                        assert(val == GL_FALSE);
//                    }
//
//                    {
//                        GLboolean val;
//                        glGetBooleanv(GL_CULL_FACE, &val);
//                        assert(val == GL_TRUE);
//                    }
//
//                    {
//                        GLboolean val;
//                        glGetBooleanv(GL_DEPTH_WRITEMASK, &val);
//                        assert(val == GL_TRUE);
//                    }
//
//                    {
//                        GLboolean val[4];
//                        glGetBooleanv(GL_COLOR_WRITEMASK, val);
//                        assert(val[0] == GL_FALSE && val[1] == GL_FALSE && val[2] == GL_FALSE && val[3] == GL_FALSE);
//                    }
//#endif
//
//                    {
//                        auto& primitiveGroup = mesh->getMeshFrontentData()->getPrimitiveGroup(node.m_primitiveGroup);
//
//                        GLuint startInd = primitiveGroup.m_beginIndex;
//                        GLuint numInd = primitiveGroup.m_numIndices;
//                        GLuint endInd = startInd + numInd;
//
//                        glDrawElements(getPrimitiveType(primitiveGroup.m_type), numInd, GL_UNSIGNED_SHORT, (char *)NULL + startInd * sizeof(uint16_t));
//                    }
//
//                    /*if(node.m_node->getOcclusionCull()) {
//                        glEndQuery(/*GL_SAMPLES_PASSED*//*GL_ANY_SAMPLES_PASSED);
//                    }*/
//                }
//            }
//
//            //TODO: disable skinning attrib
//        }
//
//        glDisableVertexAttribArray(posAttrib);
//    }
//
//    glBindBuffer(GL_ARRAY_BUFFER, 0);
//    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void RendererBackendGLES2::renderDebugBuffer(const DebugBuffer& debugBuffer, const illGraphics::Camera& camera, bool depthTest) {
    //TODO: don't use the fixed function for this
    
    //this won't even work on phones
    //manually go in to 3D mode while using fixed function pipeline in older OpenGL
    /*glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glMultMatrixf(glm::value_ptr(camera.getProjection()));

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glMultMatrixf(glm::value_ptr(camera.getModelView()));

    glUseProgram(0);

    glActiveTexture(GL_TEXTURE0);
    glDisable(GL_TEXTURE_2D);

    glActiveTexture(GL_TEXTURE1);
    glDisable(GL_TEXTURE_2D);

    glActiveTexture(GL_TEXTURE2);
    glDisable(GL_TEXTURE_2D);

    glActiveTexture(GL_TEXTURE3);
    glDisable(GL_TEXTURE_2D);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    if(depthTest) {
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
    }
    else {
        glDisable(GL_DEPTH_TEST);
    }

    glDepthMask(GL_FALSE);

    if(!debugBuffer.m_points.empty()) {
        glBegin(GL_POINTS);
            for(auto iter = debugBuffer.m_points.begin(); iter != debugBuffer.m_points.end(); iter++) {
                glPointSize(iter->m_size);
                glColor4fv(glm::value_ptr(iter->m_vertex.m_color));
                glVertex3fv(glm::value_ptr(iter->m_vertex.m_position));
            }
        glEnd();
    }

    if(!debugBuffer.m_lines.empty()) {
        glBegin(GL_LINES);
            for(auto iter = debugBuffer.m_lines.begin(); iter != debugBuffer.m_lines.end(); iter++) {
                glLineWidth(iter->m_thickness);

                glColor4fv(glm::value_ptr(iter->m_vertexA.m_color));
                glVertex3fv(glm::value_ptr(iter->m_vertexA.m_position));

                glColor4fv(glm::value_ptr(iter->m_vertexB.m_color));
                glVertex3fv(glm::value_ptr(iter->m_vertexB.m_position));
            }
        glEnd();
    }*/
}

void RendererBackendGLES2::render(illGraphics::RenderQueues& renderQueues, const illGraphics::Camera& camera) {
    //enable depth mask
    glDepthMask(GL_TRUE);

    //enable color mask
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);

    //enable depth func equal
    glDepthFunc(GL_LESS);
    glEnable(GL_DEPTH_TEST);
    
    //reenable face culling
    glCullFace(GL_BACK);
    glEnable(GL_CULL_FACE);

    //TODO: refactor this mesh rendering code so it's shareable with the other blend modes
    for(auto shaderIter = renderQueues.m_solidStaticMeshes.begin(); shaderIter != renderQueues.m_solidStaticMeshes.end(); shaderIter++) {
        const illGraphics::ShaderProgram * program = shaderIter->first;
        auto& materials = shaderIter->second;

        GLuint prog = getProgram(*program);
        glUseProgram(prog);

        GLint posAttrib = getProgramAttribLocation(prog, "positionIn");
        glEnableVertexAttribArray(posAttrib);

        //TODO: forward rendering on fullbright solid objects
        //GLint normAttrib = getProgramAttribLocation(prog, "normalIn");
        //glEnableVertexAttribArray(normAttrib);

        for(auto materialIter = materials.begin(); materialIter != materials.end(); materialIter++) {
            const illGraphics::Material * material = materialIter->first;
            auto& meshes = materialIter->second;

            //pass material colors
            glUniform3fv(getProgramUniformLocation(prog, "diffuseColor"), 1, glm::value_ptr(((Material::GenericMaterialProperties *)material->getMaterialProperties())->m_diffuseColor));
            //glUniform4fv(getProgramUniformLocation(prog, "specularColor"), 1, glm::value_ptr(((Material::GenericMaterialProperties *)material->getMaterialProperties())->m_specularColor));

            //textures

            //-2 means unneeded, -1 means needed and will be initialized afterwards
            GLint texCoordAttrib = -2;
            GLint tangentsAttrib = -2;
            GLint bitangentsAttrib;     //bitangents implicitly needed along with tangents

            if(!((Material::GenericMaterialProperties *)material->getMaterialProperties())->m_diffuseTexture.isNull()) {
                texCoordAttrib = -1;

                glActiveTexture(GL_TEXTURE0);
                glBindTexture(GL_TEXTURE_2D, getTexture(*((Material::GenericMaterialProperties *)material->getMaterialProperties())->m_diffuseTexture));
                glUniform1i(getProgramUniformLocation(prog, "diffuseMap"), 0);
            }

            if(!((Material::GenericMaterialProperties *)material->getMaterialProperties())->m_specularTexture.isNull()) {
                texCoordAttrib = -1;

                glActiveTexture(GL_TEXTURE1);
                glBindTexture(GL_TEXTURE_2D, getTexture(*((Material::GenericMaterialProperties *)material->getMaterialProperties())->m_specularTexture));
                glUniform1i(getProgramUniformLocation(prog, "specularMap"), 1);
            }

            if(!((Material::GenericMaterialProperties *)material->getMaterialProperties())->m_normalTexture.isNull()) {
                texCoordAttrib = -1;
                tangentsAttrib = -1;

                glActiveTexture(GL_TEXTURE2);
                glBindTexture(GL_TEXTURE_2D, getTexture(*((Material::GenericMaterialProperties *)material->getMaterialProperties())->m_normalTexture));
                glUniform1i(getProgramUniformLocation(prog, "normalMap"), 2);
            }

            if(texCoordAttrib == -1) {
                texCoordAttrib = getProgramAttribLocation(prog, "texCoordIn");
                glEnableVertexAttribArray(texCoordAttrib);
            }

            if(tangentsAttrib == -1) {
                tangentsAttrib = getProgramAttribLocation(prog, "tangentIn");
                glEnableVertexAttribArray(tangentsAttrib);

                bitangentsAttrib = getProgramAttribLocation(prog, "bitangentIn");
                glEnableVertexAttribArray(bitangentsAttrib);
            }

            //TODO: skinning attrib

            for(auto meshIter = meshes.begin(); meshIter != meshes.end(); meshIter++) {
                const illGraphics::Mesh * mesh = meshIter->first;
                auto& meshNodes = meshIter->second;

                for(auto nodeIter = meshNodes.begin(); nodeIter !=  meshNodes.end(); nodeIter++) {
                    const auto& meshInfo = *nodeIter;

                    //bind VBO
                    {
                        GLuint buffer = *((GLuint *) mesh->getMeshBackendData() + 0);
                        glBindBuffer(GL_ARRAY_BUFFER, buffer);
                    }

                    //bind IBO
                    {
                        GLuint buffer = *((GLuint *) mesh->getMeshBackendData() + 1);
                        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffer);
                    }

                    //setup positions
                    glVertexAttribPointer(posAttrib, 3, GL_FLOAT, GL_FALSE,
                        (GLsizei) mesh->getMeshFrontentData()->getVertexSize(), (char *)NULL + mesh->getMeshFrontentData()->getPositionOffset());

                    //setup tex coords
                    if(texCoordAttrib >= 0) {
                        glVertexAttribPointer(texCoordAttrib, 2, GL_FLOAT, GL_FALSE,
                            (GLsizei) mesh->getMeshFrontentData()->getVertexSize(), (char *)NULL + mesh->getMeshFrontentData()->getTexCoordOffset());
                    }

                    //setup normals
                    //glVertexAttribPointer(normAttrib, 3, GL_FLOAT, GL_FALSE,
                    //    (GLsizei) mesh->getMeshFrontentData()->getVertexSize(), (char *)NULL + mesh->getMeshFrontentData()->getNormalOffset());

                    //setup tangents
                    if(tangentsAttrib >= 0) {
                        glVertexAttribPointer(tangentsAttrib, 3, GL_FLOAT, GL_FALSE,
                            (GLsizei) mesh->getMeshFrontentData()->getVertexSize(), (char *)NULL + mesh->getMeshFrontentData()->getTangentOffset());

                        //setup bitangents
                        glVertexAttribPointer(bitangentsAttrib, 3, GL_FLOAT, GL_FALSE,
                            (GLsizei) mesh->getMeshFrontentData()->getVertexSize(), (char *)NULL + mesh->getMeshFrontentData()->getBitangentOffset());
                    }

                    //TODO: skinning

                    glUniformMatrix4fv(getProgramUniformLocation(prog, "modelViewProjection"),
                        1, false, glm::value_ptr(camera.getModelViewProjection() * meshInfo.m_meshInfo.m_node->getTransform()));

                    //glUniformMatrix3fv(getProgramUniformLocation(prog, "normalMat"),
                    //    1, false, glm::value_ptr(glm::mat3(camera.getModelView() * meshInfo.m_meshInfo.m_node->getTransform())));

                    {
                        auto& primitiveGroup = mesh->getMeshFrontentData()->getPrimitiveGroup(meshInfo.m_meshInfo.m_primitiveGroup);

                        //LOG_DEBUG("Primitive Group %u", meshInfo.m_meshInfo.m_primitiveGroup);

                        glDrawElements(getPrimitiveType(primitiveGroup.m_type), primitiveGroup.m_numIndices, GL_UNSIGNED_SHORT, (char *)NULL + primitiveGroup.m_beginIndex * sizeof(uint16_t));
                    }
                }
            }

            if(texCoordAttrib >= 0) {
                glDisableVertexAttribArray(texCoordAttrib);
            }

            if(tangentsAttrib >= 0) {
                glDisableVertexAttribArray(tangentsAttrib);
                glDisableVertexAttribArray(bitangentsAttrib);
            }

            //TODO: disable skinning attrib
        }

        glDisableVertexAttribArray(posAttrib);
        //glDisableVertexAttribArray(normAttrib);
    }

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    //disable depth mask
    glDepthMask(GL_FALSE);

    //TODO: render blended objects
}

}
