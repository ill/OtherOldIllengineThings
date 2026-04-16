#ifndef ILL_SHADER_PROGRAM_H__
#define ILL_SHADER_PROGRAM_H__

#include <cstdint>
#include <vector>
#include "../../../Util/endian.h"

#include "../../../Util/ResourceBase.h"
#include "../../../Util/ResourceManager.h"
#include "Shader.h"

namespace illGraphics {

class GraphicsBackend;

struct ShaderProgramLoader {
    ShaderProgramLoader(GraphicsBackend * backend, ShaderManager * shaderManager)
        : m_backend(backend),
        m_shaderManager(shaderManager)
    {}

    GraphicsBackend * m_backend;
    ShaderManager * m_shaderManager;
};

struct ShaderProgramLoadArgs {
    inline ShaderProgramLoadArgs(const char * path = "", uint64_t permutationMask = 0)
        : m_path(path),
        m_permuatationMask(permutationMask)
    {}

    //used for std::map
    inline bool operator<(const ShaderProgramLoadArgs& other) const {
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

class ShaderProgram : public ResourceBase<ShaderProgramLoader, ShaderProgramLoadArgs> {
public:
    //TODO: move this somewhere else?
    enum class GenericFeature {
        FORWARD = 1 << 0,               ///<Doing a forward render
        LIGHT = 1 << 1,                 ///<Forward lighting is enabled

        POSITIONS = 1 << 2,             ///<Positions are being sent
        NORMALS = 1 << 3,               ///<Normals are being sent
        SKINNING = 1 << 4,              ///<Skinning info is being sent
        
        //TODO: add stuff about billboarding

        DIFFUSE_MAP = 1 << 5,           ///<Diffuse map is enabled, implies texture coordinates are sent
        SPECULAR_MAP = 1 << 6,          ///<Specular map is enabled, implies texture coordinates are sent
        EMISSIVE_MAP = 1 << 7,          ///<Emissive map is enabled, implies texture coordinates are sent
        NORMAL_MAP = 1 << 8,            ///<Normal map is enabled, implies texture coordinates and tangents are sent
        ALPHA_DISTANCE_MAP = 1 << 9     ///<Alpha mask distance field is enabled, implies texture coordinates are sent
    };

    ShaderProgram()
        : ResourceBase(),
        m_shaderProgramData(NULL) 
    {}

    virtual ~ShaderProgram() {
        unload();
    }

    void unload();
    void reload(ShaderProgramLoader * loader);

    inline void loadInternal(ShaderProgramLoader * loader, const std::vector<RefCountPtr<Shader> >& shaderList) {
        unload();

        m_loader = loader;

        m_state = RES_LOADING;

        m_shaders = shaderList;

        build();
    }

    inline void * getShaderProgram() const { 
        return m_shaderProgramData; 
    }
        
private:
    void build();

    std::vector<RefCountPtr<Shader> > m_shaders;
    void * m_shaderProgramData;
};

typedef ResourceManager<ShaderProgram, ShaderProgramLoader, ShaderProgramLoadArgs> ShaderProgramManager;
}

#endif
