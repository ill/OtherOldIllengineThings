#ifndef ILL_MATERIAL_H_
#define ILL_MATERIAL_H_

#include <cassert>
#include <istream>

#include <glm/glm.hpp>

#include "../../../Util/ResourceBase.h"
#include "../../../Util/ResourceManager.h"
#include "ShaderProgram.h"
#include "Texture.h"

namespace illGraphics {

struct MaterialLoader {
    MaterialLoader(ShaderProgramManager * shaderProgramManager, TextureManager * textureManager)
        : m_shaderProgramManager(shaderProgramManager),
        m_textureManager(textureManager),
        m_forceForwardRendering(false)
    {}

    bool m_forceForwardRendering;
    ShaderProgramManager * m_shaderProgramManager;
    TextureManager * m_textureManager;
};

class Material : public ResourceBase<MaterialLoader> {
public:
    enum class BlendMode {
		NONE,                           ///<solid object, no blending
		ALPHA,                          ///<alpha blended
		PREMULT_ALPHA,                  ///<premultiplied alpha blended
		ADDITIVE                        ///<additively blended
    };

    enum class BillboardMode {
        NONE,                           ///<no billboarding
        XY,                             ///<the object is billboarded to face the camera in the x,y plane only
        XYZ                             ///<the object is fully billboarded to face the camera
    };

    /**
    Since the material system isn't as flexible as I would like, 
    I'm hardcoding some options in order to gain flexibility through the C++ code at least.
    This way I can still get some really crazy effects on some surfaces.

    It's not ideal, but in the future I'll see if I can get a Node based material editor like in Unreal Engine.
    That'll be the day...
    */
    enum class MaterialType {
        GENERIC                         ///<the most widely used material, to get some really crazy effects, write some custom shaders
    };

    struct MaterialProperties {
        virtual ~MaterialProperties() {}
        virtual void load(std::istream& stream, MaterialLoader * loader, const char * matFilePath) = 0;

        MaterialType m_materialType;
        BlendMode m_blendMode;

    protected:
        MaterialProperties(MaterialType materialType, BlendMode blendMode)
            : m_materialType(materialType),
            m_blendMode(blendMode)
        {}
    };

    struct GenericMaterialProperties : public MaterialProperties {
        GenericMaterialProperties()
            : MaterialProperties(MaterialType::GENERIC, BlendMode::NONE),
            
            m_noLighting(false),
            m_skinning(false),
            
            m_alphaTest(0.0f),

            m_diffuseTextureIndex(-1),
            m_specularTextureIndex(-1),
            m_emissiveTextureIndex(-1),
            m_normalTextureIndex(-1),
            m_alphaDistanceTextureIndex(-1),

            m_diffuseColor(1.0f),
            m_specularColor(1.0f),
            m_emissiveColor(0.0f),

            m_normalMultiplier(1.0f),
            m_alphaDistanceMultiplier(1.0f)
        {}

        virtual ~GenericMaterialProperties() {}

        void load(std::istream& stream, MaterialLoader * loader, const char * matFilePath);
            
        bool m_noLighting;
        bool m_skinning;

        float m_alphaTest;

        int m_diffuseTextureIndex;
        int m_specularTextureIndex;
        int m_emissiveTextureIndex;
        int m_normalTextureIndex;
        int m_alphaDistanceTextureIndex;

	    RefCountPtr<Texture> m_diffuseTexture;
	    RefCountPtr<Texture> m_specularTexture;
	    RefCountPtr<Texture> m_emissiveTexture;
	    RefCountPtr<Texture> m_normalTexture;    
        RefCountPtr<Texture> m_alphaDistanceTexture;

        glm::vec4 m_diffuseColor;
        glm::vec4 m_specularColor;
        glm::vec3 m_emissiveColor;
        float m_normalMultiplier;
        float m_alphaDistanceMultiplier;

        RefCountPtr<ShaderProgram> m_depthPassProgram;
	    RefCountPtr<ShaderProgram> m_shaderProgram;
    };
    
	Material()
        : ResourceBase(),
        m_materialProperties(NULL)
    {}

    virtual ~Material() {
        unload();
    }

    virtual void unload();
    virtual void reload(MaterialLoader * loader);
    	
    inline const MaterialProperties * getMaterialProperties() const {
        return m_materialProperties;
    }

private:
    MaterialProperties * m_materialProperties;
};

typedef ResourceManager<Material, MaterialLoader> MaterialManager;

}

#endif