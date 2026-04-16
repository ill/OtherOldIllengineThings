#include "Shader.h"
#include "../../API/GraphicsBackend.h"

#include "../../../Util/osDef.h"

#if CURR_OS == OS_IOS
#include "../../../iOs/iOsFile.h"
#endif

using namespace std;

namespace illGraphics {

void Shader::unload() {
    if(m_state == RES_LOADING) {
        LOG_FATAL_ERROR("Attempting to unload shader while it's loading");
    }

    if(m_state == RES_UNINITIALIZED || m_state == RES_UNLOADED) {
        return;
    }

    m_loader->unloadShader(&m_shaderData);

    m_state = RES_UNLOADED;
}

//TODO: Maybe add some error checking to check for invalid masks to this if I have problems
//ex: creating both a fragment shader and a vertex shader, creating two different shaders at a time, stuff like that...
void Shader::reload(GraphicsBackend * backend) {
    unload();

    m_loader = backend;

    m_state = RES_LOADING;

    /////////////////////////////////////
    //determine shader type and path

    std::string path;
    Type shaderType;
    std::string defines;

    if(m_loadArgs.m_path.compare("generic_v") == 0) {
        shaderType = Type::VERTEX;

#if CURR_OS == OS_IOS
        path = illIOs::getPathForResource("generic_v", "glsl");
#else
        path = "assets/shaders/generic_v.glsl";
#endif


        ///////////////////////////////////////
        //determine shader includes
        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericVertexFeature::POSITIONS) {
            defines += "#define POSITION_TRANSFORM\n";
        }

        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericVertexFeature::NORMALS) {
            defines += "#define NORMAL_ATTRIBUTE\n";
        }

        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericVertexFeature::TEX_COORDS) {
            defines += "#define TEX_COORD_ATTRIBUTE\n";
        }

        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericVertexFeature::TANGENTS) {
            defines += "#define TANGENT_ATTRIBUTE\n";
        }

        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericVertexFeature::SKINNING) {
            defines += "#define SKELETAL_ANIMATION\n";
        }
    }
    else if(m_loadArgs.m_path.compare("generic_f") == 0) {
        shaderType = Type::FRAGMENT;

#if CURR_OS == OS_IOS
        path = illIOs::getPathForResource("generic_f", "glsl");
#else
        path = "assets/shaders/generic_f.glsl";
#endif

        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFragmentFeature::NORMALS) {
            defines += "#define NORMAL_ATTRIBUTE\n";
        }

        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFragmentFeature::TEX_COORDS) {
            defines += "#define TEX_COORD_ATTRIBUTE\n";
        }

        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFragmentFeature::TANGENTS) {
            defines += "#define TANGENT_ATTRIBUTE\n";
        }


        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFragmentFeature::DIFFUSE_MAP) {
            defines += "#define DIFFUSE_MAP\n";
        }

        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFragmentFeature::SPECULAR_MAP) {
            defines += "#define SPECULAR_MAP\n";
        }

        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFragmentFeature::EMISSIVE_MAP) {
            defines += "#define EMISSIVE_MAP\n";
        }

        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFragmentFeature::NORMAL_MAP) {
            defines += "#define NORMAL_MAP\n";
        }

        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFragmentFeature::ALPHA_DISTANCE_MAP) {
            defines += "#define ALPHA_DISTANCE_MAP\n";
        }


        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFragmentFeature::LIGHTING) {
            defines += "#define LIGHTING\n";
        }
    }
    else if(m_loadArgs.m_path.compare("deferred_f") == 0) {
        shaderType = Type::FRAGMENT;

#if CURR_OS == OS_IOS
        path = illIOs::getPathForResource("deferred_f", "glsl");
#else
        path = "assets/shaders/deferred_f.glsl";
#endif

        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFragmentFeature::NORMALS) {
            defines += "#define NORMAL_ATTRIBUTE\n";
        }

        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFragmentFeature::TEX_COORDS) {
            defines += "#define TEX_COORD_ATTRIBUTE\n";
        }

        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFragmentFeature::TANGENTS) {
            defines += "#define TANGENT_ATTRIBUTE\n";
        }


        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFragmentFeature::DIFFUSE_MAP) {
            defines += "#define DIFFUSE_MAP\n";
        }

        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFragmentFeature::SPECULAR_MAP) {
            defines += "#define SPECULAR_MAP\n";
        }

        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFragmentFeature::EMISSIVE_MAP) {
            defines += "#define EMISSIVE_MAP\n";
        }

        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFragmentFeature::NORMAL_MAP) {
            defines += "#define NORMAL_MAP\n";
        }

        if(m_loadArgs.m_permuatationMask & (uint64_t) GenericFragmentFeature::ALPHA_DISTANCE_MAP) {
            defines += "#define ALPHA_DISTANCE_MAP\n";
        }
    }

    m_loader->loadShader(&m_shaderData, path.c_str(), shaderType, defines.c_str());

    m_state = RES_LOADED;
}

void Shader::loadInternal(GraphicsBackend * renderer, const char * path, Type shaderType, const char * defines) {
    unload();

    m_loader = renderer;

    m_state = RES_LOADING;

    m_loader->loadShader(&m_shaderData, path, shaderType, defines);

    m_state = RES_LOADED;
}

}
