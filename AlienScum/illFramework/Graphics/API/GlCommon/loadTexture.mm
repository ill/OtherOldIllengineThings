#import <GLKit/GLKit.h>

#include "glInclude.h"
#include "glLogging.h"
#include "GlBackend.h"
#include "../../Objects/Material/Texture.h"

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

namespace illGraphics {
    
#if CURR_OS == OS_IOS
void GlBackend::loadTexture(void ** textureData, const char * path, Texture::Wrap wrapS, Texture::Wrap wrapT) {
    NSDictionary * textureOperations = [NSDictionary dictionaryWithObjectsAndKeys:[NSNumber numberWithBool:YES], GLKTextureLoaderGenerateMipmaps,
                                        [NSNumber numberWithBool:NO], GLKTextureLoaderOriginBottomLeft,
                                        nil];
    NSError * textureLoadError;
    
    GLKTextureInfo * textureInfo = [GLKTextureLoader textureWithContentsOfFile:[NSString stringWithUTF8String:path]
                                                                       options:textureOperations
                                                                         error:&textureLoadError];
    
    /////////////////////////////
    //set texture attributes
    if(textureInfo == nil) {
        LOG_FATAL_ERROR("Error loading texture %s", path);
    }
    
    GLuint textureName = textureInfo.name;
    
    glActiveTexture(GL_TEXTURE0);
    
    glBindTexture(GL_TEXTURE_2D, textureName);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, getTextureWrap(wrapS));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, getTextureWrap(wrapT));
    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    
    /////////////////////////////
    //check for gl errors
    ERROR_CHECK_OPENGL;
    
    *textureData = new GLuint;
    memcpy(*textureData, &textureName, (unsigned long) sizeof(GLuint));
}
#endif

void GlBackend::unloadTexture(void ** textureData) {
    glDeleteTextures(1, (GLuint *)(*textureData));
    delete (GLuint *) *textureData;
    *textureData = NULL;
    
    ERROR_CHECK_OPENGL;
}
    
}