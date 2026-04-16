#include "Texture.h"
#include "../../API/GraphicsBackend.h"

#include "../../../Logging/logging.h"
#include "../../../FileSystem/FileSystem.h"
#include "../../../FileSystem/File.h"

#include "../../../Util/osDef.h"

#if CURR_OS == OS_IOS
#include "../../../iOs/iOsFile.h"
#endif

namespace illGraphics {

void Texture::unload() {
    if(m_state == RES_LOADING) {
        LOG_FATAL_ERROR("Attempting to unload texture while it's loading");
    }

    if(m_state == RES_UNINITIALIZED || m_state == RES_UNLOADED) {
        return;
    }

    m_loader->unloadTexture(&m_textureData);

    m_state = RES_UNLOADED;
}

void Texture::reload(GraphicsBackend * backend) {
    unload();

    m_loader = backend;

    m_state = RES_LOADING;

    //defaults
    std::string path = m_loadArgs;
    Wrap wrapS = Wrap::REPEAT;
    Wrap wrapT = Wrap::REPEAT;

    //check if this is a .illtxtr file (For now it has to be lower case)
    if(std::string(getFileExtension(path.c_str())).compare("illtxtr") == 0) {
        //get the folder path to this file
        std::string folderPath = path.substr(0, path.find_last_of('/'));

        //read file into string stream, not the most efficient method but whatever, texture files are tiny right now
        illFileSystem::File * openFile = illFileSystem::fileSystem->openRead(path.c_str());

        bool foundPath = false;
        bool foundWrapS = false;
        bool foundWrapT = false;

        const char * textureFilePath = path.c_str();

        size_t size = openFile->getSize();

        char * textBuffer = new char[size + 1];
        openFile->read(textBuffer, size);
        delete openFile;
        textBuffer[size] = 0;

        std::stringstream txtrStream(textBuffer);
        delete[] textBuffer;


        while(txtrStream.good()) {
            std::string token;
            txtrStream >> token;

            if(token.compare("path") == 0) {
                if(foundPath) {
                    LOG_ERROR("Texture file %s has a duplicate path definition.", textureFilePath);
                }

                foundPath = true;
                txtrStream >> path;

#if CURR_OS == OS_IOS
                size_t dotPos = path.find_last_of('.');
                std::string ext;

                if(dotPos != std::string::npos) {
                    ext = path.substr(dotPos);
                    path = path.substr(0, dotPos);
                }

                path = illIOs::getPathForResource(path.c_str(), ext.c_str());
#else
                //make the path be relative to this file
                path = folderPath + '/' + path;
#endif
            }
            else if(token.compare("wrapS") == 0) {
                if(foundWrapS) {
                    LOG_ERROR("Texture file %s has a duplicate wrapS definition.", textureFilePath);
                }

                foundWrapS = true;

                txtrStream >> token;

                if(token.compare("repeat") == 0) {
                    wrapS = Wrap::REPEAT;
                }
                if(token.compare("clampToEdge") == 0) {
                    wrapS = Wrap::CLAMP_TO_EDGE;
                }
                else {
                    LOG_ERROR("Invalid option %s specified for wrapS in texture file %s", token.c_str(), textureFilePath);
                }
            }
            else if(token.compare("wrapT") == 0) {
                if(foundWrapT) {
                    LOG_ERROR("Texture file %s has a duplicate wrapT definition.", textureFilePath);
                }

                foundWrapT = true;

                txtrStream >> token;

                if(token.compare("repeat") == 0) {
                    wrapT = Wrap::REPEAT;
                }
                if(token.compare("clampToEdge") == 0) {
                    wrapT = Wrap::CLAMP_TO_EDGE;
                }
                else {
                    LOG_ERROR("Invalid option %s specified for wrapT in texture file %s", token.c_str(), textureFilePath);
                }
            }
            else {
                LOG_ERROR("Invalid parameter %s specified for in texture file %s", token.c_str(), textureFilePath);
            }
        }

        if(!foundPath) {
            LOG_FATAL_ERROR("Texture file %s does not have a path definition.", textureFilePath);
        }
    }

    //load texture with defaults
    m_loader->loadTexture(&m_textureData, path.c_str(), wrapS, wrapT);

    m_state = RES_LOADED;
}

}
