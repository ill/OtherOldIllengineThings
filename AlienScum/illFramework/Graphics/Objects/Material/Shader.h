#ifndef ILL_SHADER_H__
#define ILL_SHADER_H__

#include <stdint.h>

#include "../../../Util/ResourceBase.h"
#include "../../../Util/ResourceManager.h"

namespace illGraphics {

class GraphicsBackend;

struct ShaderLoadArgs {
    inline ShaderLoadArgs(const char * path = "", uint64_t permutationMask = 0)
        : m_path(path),
        m_permuatationMask(permutationMask)
    {}

    //used for std::map
    inline bool operator<(const ShaderLoadArgs& other) const {
        int pathComp = m_path.compare(other.m_path);
        
        if(pathComp < 0) {
            return true;
        }
        else if(pathComp == 0) {
            return m_permuatationMask < other.m_permuatationMask;
        }

        return false;
    }

    std::string m_path;
    uint64_t m_permuatationMask;
};

class Shader : public ResourceBase<GraphicsBackend, ShaderLoadArgs> {
public:
    enum class Type {
        VERTEX,
        GEOMETRY,
        FRAGMENT
    };

    ////////////
    //Generic Shader info    
    enum class GenericVertexFeature {
        POSITIONS = 1 << 0,              ///<Positions are being sent
        NORMALS = 1 << 1,                ///<Normals are being sent
        TEX_COORDS = 1 << 2,             ///<Texture coordinates are being sent
        TANGENTS = 1 << 3,               ///<Tangents coordinates are being sent
		SKINNING = 1 << 4                ///<Skeletal animation skinning data is being sent

        //TODO colors and speculars
    };

    enum class GenericFragmentFeature {
        NORMALS = 1 << 0,                ///<Normals are being sent
        TEX_COORDS = 1 << 1,             ///<Texture coordinates are being sent
        TANGENTS = 1 << 2,               ///<Tangents coordinates are being sent

        DIFFUSE_MAP = 1 << 3,            ///<Diffuse map is enabled
        SPECULAR_MAP = 1 << 4,           ///<Specular map is enabled
        EMISSIVE_MAP = 1 << 5,           ///<Emissive map is enabled
        NORMAL_MAP = 1 << 6,             ///<Normal map is enabled
        ALPHA_DISTANCE_MAP = 1 << 7,     ///<Alpha mask distance map is enabled

        LIGHTING = 1 << 8,               ///<Forward Lighting is enabled
    };
    
    Shader()
        : ResourceBase(),
        m_shaderData(NULL)
    {}

    virtual ~Shader() {
        unload();
    }

    void unload();
    void reload(GraphicsBackend * backend);

    inline void * getShaderData() const {
        return m_shaderData; 
    }

    void loadInternal(GraphicsBackend * backend, const char * path, Type shaderType, const char * defines);

private:
    void* m_shaderData;
};

typedef ResourceManager<Shader, GraphicsBackend, ShaderLoadArgs> ShaderManager;
}

#endif
