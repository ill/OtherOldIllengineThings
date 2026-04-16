#include <cstring>

#include "glInclude.h"

#include "GlBackend.h"
#include "../../../FileSystem/FileSystem.h"
#include "../../../FileSystem/File.h"

#include "glLogging.h"

//TODO: reorganize this to have different texture loaders

#if CURR_OS == OS_WIN
#include <IL/il.h>          //TODO: temporary for now, on PC this is fine, usually nice ways to load image files exist on ios and android
//TODO: support loading s3tc and other compressed textures depending on the device
#elif CURR_OS == OS_ANDROID
#define KTX_OPENGL_ES2 1
#include <ktx.h>
#endif

inline GLenum getTextureWrap(illGraphics::Texture::Wrap wrap) {
    switch(wrap) {
    case illGraphics::Texture::Wrap::CLAMP_TO_EDGE:
        return GL_CLAMP_TO_EDGE;

    case illGraphics::Texture::Wrap::REPEAT:
        return GL_REPEAT;

    default:
        return 0;
    }
}

#if CURR_OS == OS_ANDROID
struct ETC1Header {
    char tag[6];        // "PKM 10"
    uint16_t format;         // Format == number of mips (== zero)
    uint16_t texWidth;       // Texture dimensions, multiple of 4 (big-endian)
    uint16_t texHeight;
    uint16_t origWidth;      // Original dimensions (big-endian)
    uint16_t origHeight;
};
#endif

namespace illGraphics {

#if CURR_OS == OS_WIN
void GlBackend::loadTexture(void ** textureData, const char * path, Texture::Wrap wrapS, Texture::Wrap wrapT) {
    //////////////////////////////////
    //declare stuff
    char * textureMemBuffer;
    size_t textureMemBufferLength;
    ILuint ilTexture;
    ILubyte* imageData = NULL;

    ///////////////////////////////////////////
    //copy texture from archive to buffer    
    illFileSystem::File * openFile = illFileSystem::fileSystem->openRead(path);
    textureMemBufferLength = openFile->getSize();

    textureMemBuffer = new char[textureMemBufferLength];

    openFile->read(textureMemBuffer, textureMemBufferLength);

    delete openFile;

    /////////////////////////////////
    //load image with DevIL
    ilGenImages(1, &ilTexture);
    ilBindImage(ilTexture);

    //make origin of images be lower left corner at all times
    ilOriginFunc(IL_ORIGIN_LOWER_LEFT);
    ilEnable(IL_ORIGIN_SET);

    if(!ilLoadL(IL_TYPE_UNKNOWN, textureMemBuffer, (ILuint) textureMemBufferLength)) {
        LOG_FATAL_ERROR("Error loading image %s", path);
    }

    ///////////////////////////////////
    //load the texture into OpenGL
    if(!ilConvertImage(IL_RGBA, IL_UNSIGNED_BYTE)) {
        LOG_FATAL_ERROR("Error converting image %s to raw data", path);
    }

    int width = ilGetInteger(IL_IMAGE_WIDTH);
    int height = ilGetInteger(IL_IMAGE_HEIGHT);
    int imageBPP = ilGetInteger(IL_IMAGE_BPP);
            
    imageData = ilGetData();

    /////////////////////////////
    //set texture attributes
    GLuint texture;

    glGenTextures(1, &texture);

    glActiveTexture(GL_TEXTURE0);

    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, getTextureWrap(wrapS));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, getTextureWrap(wrapT));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, 16.0f);

    /////////////////////////////
    //create texture in OpenGL
    gluBuild2DMipmaps(GL_TEXTURE_2D, imageBPP, /*paddedWidth, paddedHeight,*/width, height, ilGetInteger(IL_IMAGE_FORMAT), GL_UNSIGNED_BYTE, imageData);
        
    ERROR_CHECK_OPENGL;

    ilDeleteImages(1, &ilTexture);

    ///////////////////////////////////
    //clean up
    delete[] textureMemBuffer;

    *textureData = new GLuint;
    memcpy(*textureData, &texture, sizeof(GLuint));
}
#elif CURR_OS == OS_ANDROID
void GlBackend::loadTexture(void ** textureData, const char * path, Texture::Wrap wrapS, Texture::Wrap wrapT) {
    GLuint texture = 0;
    GLenum target;
    GLenum glerror;
    GLboolean isMipmapped;
    KTX_error_code ktxerror;

    char * textureMemBuffer = NULL;
    unsigned int textureMemBufferLength;

    illFileSystem::File * openFile = illFileSystem::fileSystem->openRead(path);
    textureMemBufferLength = openFile->getSize();

    textureMemBuffer = new char[textureMemBufferLength];

    openFile->read(textureMemBuffer, textureMemBufferLength);

    delete openFile;

    ktxerror = ktxLoadTextureM(textureMemBuffer, textureMemBufferLength, &texture, &target, NULL, &isMipmapped, &glerror, 0, NULL);

    LOG_DEBUG("Load texture target enum value: %d", target);
    ERROR_CHECK_OPENGL;
    if (KTX_SUCCESS == ktxerror) {
        ERROR_CHECK_OPENGL;
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(target, texture);

        if (isMipmapped) {
            /* Enable bilinear mipmapping */
            glTexParameteri(target, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_NEAREST);
        }
        else {
            glTexParameteri(target, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        }

        glTexParameteri(target, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, getTextureWrap(wrapS));
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, getTextureWrap(wrapT));
    } else {
        LOG_FATAL_ERROR("Texture %s failed to load! KTX Error: %d, GlError: %d", path, ktxerror, glerror);
    }

    ERROR_CHECK_OPENGL;

    delete[] textureMemBuffer;

    *textureData = new GLuint;
    memcpy(*textureData, &texture, (unsigned long) sizeof(GLuint));
}
#elif CURR_OS == OS_IOS

#endif

void GlBackend::unloadTexture(void ** textureData) {
    glDeleteTextures(1, (GLuint *)(*textureData));
    delete (GLuint *) *textureData;
    *textureData = NULL;

    ERROR_CHECK_OPENGL;
}

void initFont(void ** fontData, void ** charData, unsigned int charCount) {
}

void setFontData(void * fontData, void * charData, float left, float top, float width, float height) {
}

void unloadFont(void ** fontData, void ** charData, unsigned int charCount) {
}

}
