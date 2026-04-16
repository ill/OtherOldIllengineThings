#ifndef COMA_GENERATOR_LAYOUT_H_
#define COMA_GENERATOR_LAYOUT_H_

#include <glm/glm.hpp>
#include "ObjectData.h"
#include "../../../illFramework/PhysX/PhysXApi.h"

namespace Coma {

class GeneratorLayout {
public:
    struct GeneratorContext {
        RefCountPtr<ObjectData> m_currentObject;        ///<the object data type for this room
        glm::mat4 m_transform;	                        ///<the transform for this object
	    physx::PxActor * m_interectionGeom;	            ///<the intersection geometry to know if there is room for other objects here

	    GeneratorLayout * m_layout;	                    ///<the layout object used during creation of this object
	    void * m_layoutContextInfo;	                    ///<the layout specific context info
    };

    virtual void firstRoom(GeneratorContext * currentContext) = 0;
    virtual void continueRoom(GeneratorContext * currentContext) = 0;

private:

};

}

#endif