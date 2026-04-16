#include "RendererBackend.h"
#include "../../illFrameWork/Graphics/Objects/Material/ShaderProgram.h"

namespace illGraphics {

void RendererBackend::initialize(illGraphics::ShaderProgramManager * shaderProgramManager) {
    uninitialize();

    //skybox
    {
        m_skyBoxProgram = shaderProgramManager->getResource(shaderProgramManager->getIdForLoadArgs(
            illGraphics::ShaderProgramLoadArgs("generic",
                (uint64_t) illGraphics::ShaderProgram::GenericFeature::POSITIONS
                    | (uint64_t) illGraphics::ShaderProgram::GenericFeature::FORWARD
                    | (uint64_t) illGraphics::ShaderProgram::GenericFeature::DIFFUSE_MAP)));

        MeshData<> * skyBoxMeshData = new MeshData<>(36, 24, 1, MF_POSITION | MF_TEX_COORD);

        //front
        skyBoxMeshData->getPosition(0) =            glm::vec3(-0.5f, -0.5f, -0.5f);
        skyBoxMeshData->getPosition(1) =            glm::vec3(0.5f, -0.5f, -0.5f);
        skyBoxMeshData->getPosition(2) =            glm::vec3(0.5f, 0.5f, -0.5f);
        skyBoxMeshData->getPosition(3) =            glm::vec3(-0.5f, 0.5f, -0.5f);

        skyBoxMeshData->getTexCoord(0) =            glm::vec2(0.0f, 1.0f);
        skyBoxMeshData->getTexCoord(1) =            glm::vec2(1.0f, 1.0f);
        skyBoxMeshData->getTexCoord(2) =            glm::vec2(1.0f, 0.0f);
        skyBoxMeshData->getTexCoord(3) =            glm::vec2(0.0f, 0.0f);

        skyBoxMeshData->getIndices()[0] =           0;
        skyBoxMeshData->getIndices()[1] =           1;
        skyBoxMeshData->getIndices()[2] =           2;

        skyBoxMeshData->getIndices()[3] =           2;
        skyBoxMeshData->getIndices()[4] =           3;
        skyBoxMeshData->getIndices()[5] =           0;

        //back
        skyBoxMeshData->getPosition(4) =            glm::vec3(0.5f, -0.5f, 0.5f);
        skyBoxMeshData->getPosition(5) =            glm::vec3(-0.5f, -0.5f, 0.5f);
        skyBoxMeshData->getPosition(6) =            glm::vec3(-0.5f, 0.5f, 0.5f);
        skyBoxMeshData->getPosition(7) =            glm::vec3(0.5f, 0.5f, 0.5f);

        skyBoxMeshData->getTexCoord(4) =            glm::vec2(0.0f, 1.0f);
        skyBoxMeshData->getTexCoord(5) =            glm::vec2(1.0f, 1.0f);
        skyBoxMeshData->getTexCoord(6) =            glm::vec2(1.0f, 0.0f);
        skyBoxMeshData->getTexCoord(7) =            glm::vec2(0.0f, 0.0f);

        skyBoxMeshData->getIndices()[6] =           4;
        skyBoxMeshData->getIndices()[7] =           5;
        skyBoxMeshData->getIndices()[8] =           6;

        skyBoxMeshData->getIndices()[9] =           6;
        skyBoxMeshData->getIndices()[10] =          7;
        skyBoxMeshData->getIndices()[11] =          4;

        //right
        skyBoxMeshData->getPosition(8) =            glm::vec3(0.5f, -0.5f, -0.5f);
        skyBoxMeshData->getPosition(9) =            glm::vec3(0.5f, -0.5f, 0.5f);
        skyBoxMeshData->getPosition(10) =           glm::vec3(0.5f, 0.5f, 0.5f);
        skyBoxMeshData->getPosition(11) =           glm::vec3(0.5f, 0.5f, -0.5f);

        skyBoxMeshData->getTexCoord(8) =            glm::vec2(0.0f, 1.0f);
        skyBoxMeshData->getTexCoord(9) =            glm::vec2(1.0f, 1.0f);
        skyBoxMeshData->getTexCoord(10) =           glm::vec2(1.0f, 0.0f);
        skyBoxMeshData->getTexCoord(11) =           glm::vec2(0.0f, 0.0f);

        skyBoxMeshData->getIndices()[12] =          8;
        skyBoxMeshData->getIndices()[13] =          9;
        skyBoxMeshData->getIndices()[14] =          10;

        skyBoxMeshData->getIndices()[15] =          10;
        skyBoxMeshData->getIndices()[16] =          11;
        skyBoxMeshData->getIndices()[17] =          8;

        //left
        skyBoxMeshData->getPosition(12) =           glm::vec3(-0.5f, -0.5f, 0.5f);
        skyBoxMeshData->getPosition(13) =           glm::vec3(-0.5f, -0.5f, -0.5f);
        skyBoxMeshData->getPosition(14) =           glm::vec3(-0.5f, 0.5f, -0.5f);
        skyBoxMeshData->getPosition(15) =           glm::vec3(-0.5f, 0.5f, 0.5f);

        skyBoxMeshData->getTexCoord(12) =           glm::vec2(0.0f, 1.0f);
        skyBoxMeshData->getTexCoord(13) =           glm::vec2(1.0f, 1.0f);
        skyBoxMeshData->getTexCoord(14) =           glm::vec2(1.0f, 0.0f);
        skyBoxMeshData->getTexCoord(15) =           glm::vec2(0.0f, 0.0f);

        skyBoxMeshData->getIndices()[18] =          12;
        skyBoxMeshData->getIndices()[19] =          13;
        skyBoxMeshData->getIndices()[20] =          14;

        skyBoxMeshData->getIndices()[21] =          14;
        skyBoxMeshData->getIndices()[22] =          15;
        skyBoxMeshData->getIndices()[23] =          12;

        //top
        skyBoxMeshData->getPosition(16) =           glm::vec3(-0.5f, 0.5f, -0.5f);
        skyBoxMeshData->getPosition(17) =           glm::vec3(0.5f, 0.5f, -0.5f);
        skyBoxMeshData->getPosition(18) =           glm::vec3(0.5f, 0.5f, 0.5f);
        skyBoxMeshData->getPosition(19) =           glm::vec3(-0.5f, 0.5f, 0.5f);

        skyBoxMeshData->getTexCoord(16) =           glm::vec2(0.0f, 1.0f);
        skyBoxMeshData->getTexCoord(17) =           glm::vec2(1.0f, 1.0f);
        skyBoxMeshData->getTexCoord(18) =           glm::vec2(1.0f, 0.0f);
        skyBoxMeshData->getTexCoord(19) =           glm::vec2(0.0f, 0.0f);

        skyBoxMeshData->getIndices()[24] =          16;
        skyBoxMeshData->getIndices()[25] =          17;
        skyBoxMeshData->getIndices()[26] =          18;

        skyBoxMeshData->getIndices()[27] =          18;
        skyBoxMeshData->getIndices()[28] =          19;
        skyBoxMeshData->getIndices()[29] =          16;

        //bottom
        skyBoxMeshData->getPosition(20) =           glm::vec3(-0.5f, -0.5f, 0.5f);
        skyBoxMeshData->getPosition(21) =           glm::vec3(0.5f, -0.5f, 0.5f);
        skyBoxMeshData->getPosition(22) =           glm::vec3(0.5f, -0.5f, -0.5f);
        skyBoxMeshData->getPosition(23) =           glm::vec3(-0.5f, -0.5f, -0.5f);

        skyBoxMeshData->getTexCoord(20) =           glm::vec2(0.0f, 1.0f);
        skyBoxMeshData->getTexCoord(21) =           glm::vec2(1.0f, 1.0f);
        skyBoxMeshData->getTexCoord(22) =           glm::vec2(1.0f, 0.0f);
        skyBoxMeshData->getTexCoord(23) =           glm::vec2(0.0f, 0.0f);

        skyBoxMeshData->getIndices()[30] =          20;
        skyBoxMeshData->getIndices()[31] =          21;
        skyBoxMeshData->getIndices()[32] =          22;

        skyBoxMeshData->getIndices()[33] =          22;
        skyBoxMeshData->getIndices()[34] =          23;
        skyBoxMeshData->getIndices()[35] =          20;

        m_skyBoxMesh.setFrontendDataInternal(skyBoxMeshData);
        m_skyBoxMesh.frontendBackendTransferInternal(m_graphicsBackend);
    }
}

void RendererBackend::uninitialize() {
    m_skyBoxMesh.unload();
}

}
