#include <sstream>

#include "Material.h"
#include "../../API/GraphicsBackend.h"

#include "../../../Logging/logging.h"
#include "../../../FileSystem/FileSystem.h"
#include "../../../FileSystem/File.h"

#include "../../../Util/osDef.h"

#if CURR_OS == OS_IOS
#include "../../../iOs/iOsFile.h"
#endif

namespace illGraphics {

void Material::GenericMaterialProperties::load(std::istream& matStream, MaterialLoader * loader, const char * matFilePath) {
    //get the folder path to this file
    //TODO: make this more efficient later
    std::string folderPath = std::string(matFilePath).substr(0, std::string(matFilePath).find_last_of('/'));

    while(matStream.good()) {
        std::string token;
        matStream >> token;

        if(token.compare("diffuseMap") == 0) {
            if(m_diffuseTextureIndex != -1) {
                LOG_ERROR("Material file %s has a duplicate diffuse texture definition.", matFilePath);
            }
            
            matStream >> token;
#if CURR_OS == OS_IOS
            size_t dotPos = token.find_last_of('.');
            std::string ext;

            if(dotPos != std::string::npos) {
                ext = token.substr(dotPos);
                token = token.substr(0, dotPos);
            }

            token = illIOs::getPathForResource(token.c_str(), ext.c_str());
#else
            //make the path be relative to this file
            token = folderPath + '/' + token;
#endif

            m_diffuseTextureIndex = (int)loader->m_textureManager->getIdForLoadArgs(token);
        }
        else if(token.compare("specularMap") == 0) {
            if(m_specularTextureIndex != -1) {
                LOG_ERROR("Material file %s has a duplicate specular texture definition.", matFilePath);
            }
            
            matStream >> token;
            m_specularTextureIndex = (int)loader->m_textureManager->getIdForLoadArgs(token);
        }
        else if(token.compare("emissiveMap") == 0) {
            if(m_emissiveTextureIndex != -1) {
                LOG_ERROR("Material file %s has a duplicate emissive texture definition.", matFilePath);
            }
            
            matStream >> token;
            m_emissiveTextureIndex = (int)loader->m_textureManager->getIdForLoadArgs(token);
        }
        else if(token.compare("normalMap") == 0) {
            if(m_normalTextureIndex != -1) {
                LOG_ERROR("Material file %s has a duplicate emissive texture definition.", matFilePath);
            }
            
            matStream >> token;
            m_normalTextureIndex = (int)loader->m_textureManager->getIdForLoadArgs(token);
        }
        else if(token.compare("alphaDistanceMaskMap") == 0) {
            if(m_normalTextureIndex != -1) {
                LOG_ERROR("Material file %s has a duplicate alpha distance mask texture definition.", matFilePath);
            }
            
            matStream >> token;
            m_alphaDistanceTextureIndex = (int)loader->m_textureManager->getIdForLoadArgs(token);
        }
        else if(token.compare("diffuseColor") == 0) {
            for(size_t i = 0; i < 4; ++i) {            
                matStream >> m_diffuseColor[i];
            }
        }
        else if(token.compare("specularColor") == 0) {
            for(size_t i = 0; i < 4; ++i) {            
                matStream >> m_specularColor[i];
            }
        }
        else if(token.compare("emissiveColor") == 0) {
            for(size_t i = 0; i < 3; ++i) {            
                matStream >> m_specularColor[i];
            }
        }
        else if(token.compare("normalMultiplier") == 0) {
            matStream >> m_normalMultiplier;
        }
        else if(token.compare("alphaDistanceMultiplier") == 0) {
            matStream >> m_alphaDistanceMultiplier;
        }
        else if(token.compare("alphaTest") == 0) {
            matStream >> m_alphaTest;
        }
        else if(token.compare("blend") == 0) {
            matStream >> token;

            if(token.compare("none") == 0) {
                m_blendMode = BlendMode::NONE;
            }
            else if(token.compare("additive") == 0) {
                m_blendMode = BlendMode::ADDITIVE;
            }
            else if(token.compare("alpha") == 0) {
                m_blendMode = BlendMode::ALPHA;
            }
            else if(token.compare("premultipliedAlpha") == 0) {
                m_blendMode = BlendMode::PREMULT_ALPHA;
            }
            else {
                LOG_ERROR("Invalid option %s specified for blend mode in material file %s", token.c_str(), matFilePath);
            }
        }
        else if(token.compare("noLighting") == 0) {
            m_noLighting = true;
        }
        else if(token.compare("skinning") == 0) {
            m_skinning = true;
        }
        else {
            LOG_ERROR("Invalid parameter %s specified for in material file %s", token.c_str(), matFilePath);
        }
    }

    //load textures
    uint64_t shaderMask = (uint64_t) ShaderProgram::GenericFeature::POSITIONS;
    uint64_t depthShaderMask = (uint64_t) ShaderProgram::GenericFeature::POSITIONS 
        | (uint64_t) ShaderProgram::GenericFeature::FORWARD;

    bool normalsNeeded = false;

    //diffuse
    if(m_diffuseTextureIndex >= 0) {
        m_diffuseTexture = loader->m_textureManager->getResource(m_diffuseTextureIndex);
        shaderMask |= (uint64_t) ShaderProgram::GenericFeature::DIFFUSE_MAP;
    }
    
    //emissive
    if(m_emissiveTextureIndex >= 0) {
        m_emissiveTexture = loader->m_textureManager->getResource(m_emissiveTextureIndex);
        shaderMask |= (uint64_t) ShaderProgram::GenericFeature::EMISSIVE_MAP;
    }
    
    //specular
    if(m_specularTextureIndex >= 0 && !m_noLighting) {
        m_specularTexture = loader->m_textureManager->getResource(m_specularTextureIndex);
        shaderMask |= (uint64_t) ShaderProgram::GenericFeature::SPECULAR_MAP;
        normalsNeeded = true;
    }

    //normals
    if(m_normalTextureIndex >= 0 && !m_noLighting) {
        m_normalTexture = loader->m_textureManager->getResource(m_normalTextureIndex);
        shaderMask |= (uint64_t) ShaderProgram::GenericFeature::NORMAL_MAP;
        normalsNeeded = true;
    }

    //alpha distance texture
    if(m_alphaDistanceTextureIndex >= 0) {
        m_alphaDistanceTexture = loader->m_textureManager->getResource(m_alphaDistanceTextureIndex);
        shaderMask |= (uint64_t) ShaderProgram::GenericFeature::ALPHA_DISTANCE_MAP;
    }
    
    //check if should do forward rendering instead of deferred shading
    if(loader->m_forceForwardRendering || m_blendMode != BlendMode::NONE) {
        shaderMask |= (uint64_t) ShaderProgram::GenericFeature::FORWARD;

        if(!m_noLighting) {
            shaderMask |= (uint64_t) ShaderProgram::GenericFeature::LIGHT;
        }
    }
    else {
        normalsNeeded = true;   //normals are needed for deferred shading
    }

    //if any textures or lighting are used that may benefit from normals and no lighting isn't on
    if(normalsNeeded && !m_noLighting) {
        shaderMask |= (uint64_t) ShaderProgram::GenericFeature::NORMALS;
    }
        
    //TODO: billboarding mode

    //skinning
    if(m_skinning) {
        shaderMask |= (uint64_t) ShaderProgram::GenericFeature::SKINNING;
        depthShaderMask |= (uint64_t) ShaderProgram::GenericFeature::SKINNING;
    }

    //load render pass shader
    m_shaderProgram = loader->m_shaderProgramManager->getResource(loader->m_shaderProgramManager->getIdForLoadArgs(ShaderProgramLoadArgs("generic", shaderMask)));

    //load depth pass shader
    if(m_blendMode == BlendMode::NONE) {
        m_depthPassProgram = loader->m_shaderProgramManager->getResource(loader->m_shaderProgramManager->getIdForLoadArgs(ShaderProgramLoadArgs("generic", depthShaderMask)));
    }
}

void Material::unload() {
    if(m_state == RES_LOADING) {
        LOG_FATAL_ERROR("Attempting to unload material while it's loading");
    }

    if(m_state == RES_UNINITIALIZED || m_state == RES_UNLOADED) {
        return;
    }

    delete m_materialProperties;
    m_materialProperties = NULL;

    m_state = RES_UNLOADED;
}

void Material::reload(MaterialLoader * rendererBackend) {
    unload();

    m_loader = rendererBackend;

    m_state = RES_LOADING;

    //read file into string stream, not the most efficient method but whatever, material files are tiny right now
    //I might make them more complex with nodes and stuff later, and by then you'll need a tool and I'll just save materials as binary files
    illFileSystem::File * openFile = illFileSystem::fileSystem->openRead(m_loadArgs.c_str());
    size_t size = openFile->getSize();

    char * textBuffer = new char[size + 1];
    openFile->read(textBuffer, size);
    delete openFile;
    textBuffer[size] = 0;

    std::stringstream matStream(textBuffer);
    delete[] textBuffer;
        
    //parse the mat file
    while(matStream.good()) {
        /*std::string token;
        matStream >> token;

        if(token.compare("generic") == 0) {*/
            m_materialProperties = new GenericMaterialProperties();
            m_materialProperties->load(matStream, m_loader, m_loadArgs.c_str());
        /*}
        else {
            LOG_FATAL_ERROR("Material file %s specified invalid shader of type %s.  Expecting generic.", m_loadArgs.c_str(), token.c_str());
        }*/
    }
    
    m_state = RES_LOADED;
}

}
