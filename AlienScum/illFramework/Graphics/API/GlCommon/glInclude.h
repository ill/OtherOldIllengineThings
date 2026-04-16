#ifndef ILL_GL_INCLUDE_H_
#define ILL_GL_INCLUDE_H_

#include "../../../Util/osDef.h"

#if CURR_OS == OS_WIN

#include <GL/glew.h>

//pretty much avoid touching this exposed variable unless you need to set it
//it's done this way for performance reasons since EVERY gl* function call uses the glewGetContext function.
/*
extern GLEWContext * glewContext;
inline GLEWContext * glewGetContext() {
    return glewContext;
}
*/

#elif CURR_OS == OS_ANDROID

#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>

#elif CURR_OS == OS_IOS

#include <OpenGLES/ES2/gl.h>
#include <OpenGLES/ES2/glext.h>

#endif




#endif
