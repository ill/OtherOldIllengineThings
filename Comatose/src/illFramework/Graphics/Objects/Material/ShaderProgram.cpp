#include <GL/glew.h>

#include "ShaderProgram.h"
#include "Shader.h"
#include "../../API/GraphicsBackend.h"

using namespace std;

namespace illGraphics {

void ShaderProgram::unload() {
    if(m_state == RES_LOADING) {
        LOG_FATAL_ERROR("Attempting to unload shader program while it's loading");
    }

    if(m_state == RES_UNINITIALIZED || m_state == RES_UNLOADED) {
        return;
    }

    m_loader->m_backend->unloadShaderProgram(&m_shaderProgramData);

    m_state = RES_UNLOADED;
}

void ShaderProgram::reload(ShaderProgramLoader * loader) {   
    unload();

    m_loader = loader;

    m_state = RES_LOADING;

    //figure out the shaders to load for the needed features

    //generic
    if(m_loadArgs.m_path.compare("generic") == 0) {
        //vertex shader
        {
            //the main vertex shader
            uint64_t shaderPermutationMask = 0;

            if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFeature::POSITIONS) {
                shaderPermutationMask |= (uint64_t) Shader::GenericVertexFeature::POSITIONS;
            }

            if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFeature::NORMALS) {
                shaderPermutationMask |= (uint64_t) Shader::GenericVertexFeature::NORMALS;
            }

            if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFeature::DIFFUSE_MAP 
                || m_loadArgs.m_permuatationMask & (uint64_t) GenericFeature::SPECULAR_MAP 
                || m_loadArgs.m_permuatationMask & (uint64_t) GenericFeature::EMISSIVE_MAP) {
                shaderPermutationMask |= (uint64_t) Shader::GenericVertexFeature::TEX_COORDS;
            }

            if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFeature::NORMAL_MAP) {
                shaderPermutationMask |= (uint64_t) Shader::GenericVertexFeature::TEX_COORDS;
                shaderPermutationMask |= (uint64_t) Shader::GenericVertexFeature::TANGENTS;
            }

            if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFeature::SKINNING) {
                shaderPermutationMask |= (uint64_t) Shader::GenericVertexFeature::SKINNING;
            }
            
            m_shaders.push_back(m_loader->m_shaderManager->getResource(m_loader->m_shaderManager->getIdForLoadArgs(ShaderLoadArgs("generic_v", shaderPermutationMask))));
        }

        //fragment shader
        {
            uint64_t shaderPermutationMask = 0;

            if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFeature::LIGHT) {
                shaderPermutationMask |= (uint64_t) Shader::GenericFragmentFeature::LIGHTING;
            }

            if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFeature::NORMALS) {
                shaderPermutationMask |= (uint64_t) Shader::GenericFragmentFeature::NORMALS;
            }

            if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFeature::DIFFUSE_MAP) {
                shaderPermutationMask |= (uint64_t) Shader::GenericFragmentFeature::DIFFUSE_MAP;
                shaderPermutationMask |= (uint64_t) Shader::GenericFragmentFeature::TEX_COORDS;
            }

            if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFeature::SPECULAR_MAP) {
                shaderPermutationMask |= (uint64_t) Shader::GenericFragmentFeature::SPECULAR_MAP;
                shaderPermutationMask |= (uint64_t) Shader::GenericFragmentFeature::TEX_COORDS;
            }

            if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFeature::EMISSIVE_MAP) {
                shaderPermutationMask |= (uint64_t) Shader::GenericFragmentFeature::EMISSIVE_MAP;
                shaderPermutationMask |= (uint64_t) Shader::GenericFragmentFeature::TEX_COORDS;
            }

            if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFeature::NORMAL_MAP) {
                shaderPermutationMask |= (uint64_t) Shader::GenericFragmentFeature::NORMAL_MAP;
                shaderPermutationMask |= (uint64_t) Shader::GenericFragmentFeature::TEX_COORDS;
                shaderPermutationMask |= (uint64_t) Shader::GenericFragmentFeature::TANGENTS;
            }

            if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFeature::ALPHA_DISTANCE_MAP) {
                shaderPermutationMask |= (uint64_t) Shader::GenericFragmentFeature::ALPHA_DISTANCE_MAP;
                shaderPermutationMask |= (uint64_t) Shader::GenericFragmentFeature::TEX_COORDS;
            }
            
            if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFeature::FORWARD) {
                m_shaders.push_back(m_loader->m_shaderManager->getResource(m_loader->m_shaderManager->getIdForLoadArgs(ShaderLoadArgs("generic_f", shaderPermutationMask))));
            }
            else {
                m_shaders.push_back(m_loader->m_shaderManager->getResource(m_loader->m_shaderManager->getIdForLoadArgs(ShaderLoadArgs("deferred_f", shaderPermutationMask))));
            }
        }
    }
    else {
        LOG_FATAL_ERROR("Invalid Shader Program name %s", m_loadArgs.m_path.c_str());
    }
    
    build();
}

void ShaderProgram::build() {
    m_loader->m_backend->loadShaderProgram(&m_shaderProgramData, m_shaders);

    m_state = RES_LOADED;
}

}
