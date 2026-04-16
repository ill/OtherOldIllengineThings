#include <rapidxml.hpp>

#include "PhysicsMaterial.h"
#include "../../FileSystem/FileSystem.h"
#include "../../FileSystem/File.h"

namespace illPhysX {
void PhysicsMaterial::unload() {
    if(m_state == RES_LOADING) {
        LOG_FATAL_ERROR("Attempting to unload physics material while it's loading");
    }

    if(m_state == RES_UNINITIALIZED || m_state == RES_UNLOADED) {
        return;
    }

    m_material->release();

    m_state = RES_UNLOADED;
}

const std::string PHYS_MAT_TOK("physMat");
const std::string NAME_TOK("name");
const std::string IMPACT_TOK("impact");
const std::string DYNAMIC_FRICTION_TOK("dynamicFriction");
const std::string STATIC_FRICTION_TOK("staticFriction");
const std::string RESTITUTION_TOK("restitution");

void PhysicsMaterial::reload(PhysXApi * backend) {
    unload();

    m_state = RES_LOADING;

    m_loader = backend;

    illFileSystem::File * openFile = illFileSystem::fileSystem->openRead(m_loadArgs.c_str());
    size_t size = openFile->getSize();

    char * textBuffer = new char[size + 1];
    openFile->read(textBuffer, size);
    delete openFile;
    textBuffer[size] = 0;

    rapidxml::xml_document<> xmlDoc;
    xmlDoc.parse<0>(textBuffer);
    
    physx::PxReal dynamicFriction = 0.5f;
    physx::PxReal staticFriction = 0.5f;
    physx::PxReal restitution = 0.1f;

    auto parsePhysMat = [&] (rapidxml::xml_document<> * xmlDoc) {
        bool physMatDefined = false;

        for(rapidxml::xml_node<> * node = xmlDoc->first_node(); node; node = node->next_sibling()) {
            if(rapidxml::internal::compare(node->name(), node->name_size(), PHYS_MAT_TOK.c_str(), PHYS_MAT_TOK.length(), false)) {
                if(physMatDefined) {
                    LOG_ERROR("Theme already defined.");
                    return false;
                }

                physMatDefined = true;
                
                bool nameDefined = false;
                bool impactDefined = false;
                bool dynamicFrictionDefined = false;
                bool staticFrictionDefined = false;
                bool restitutionDefined = false;

                for(rapidxml::xml_attribute<> * attr = node->first_attribute(); attr; attr = attr->next_attribute()) {
                    if(rapidxml::internal::compare(attr->name(), attr->name_size(), NAME_TOK.c_str(), NAME_TOK.length(), false)) {
                        if(nameDefined) {
                            LOG_ERROR("Physics material name already defined.");
                            return false;
                        }

                        nameDefined = true;
                        m_name.assign(attr->value());
                    }
                    else if(rapidxml::internal::compare(attr->name(), attr->name_size(), IMPACT_TOK.c_str(), IMPACT_TOK.length(), false)) {
                        if(impactDefined) {
                            LOG_ERROR("Physics material impact already defined.");
                            return false;
                        }

                        impactDefined = true;
                        m_impact.assign(attr->value());
                    }
                    else if(rapidxml::internal::compare(attr->name(), attr->name_size(), DYNAMIC_FRICTION_TOK.c_str(), DYNAMIC_FRICTION_TOK.length(), false)) {
                        if(dynamicFrictionDefined) {
                            LOG_ERROR("Physics material dynamic friction already defined.");
                            return false;
                        }

                        dynamicFrictionDefined = true;
                        dynamicFriction = fromString<physx::PxReal>(attr->value());
                    }
                    else if(rapidxml::internal::compare(attr->name(), attr->name_size(), STATIC_FRICTION_TOK.c_str(), STATIC_FRICTION_TOK.length(), false)) {
                        if(staticFrictionDefined) {
                            LOG_ERROR("Physics material static friction already defined.");
                            return false;
                        }

                        staticFrictionDefined = true;
                        staticFriction = fromString<physx::PxReal>(attr->value());
                    }
                    else if(rapidxml::internal::compare(attr->name(), attr->name_size(), RESTITUTION_TOK.c_str(), RESTITUTION_TOK.length(), false)) {
                        if(restitutionDefined) {
                            LOG_ERROR("Physics material restitution already defined.");
                            return false;
                        }

                        restitutionDefined = true;
                        restitution = fromString<physx::PxReal>(attr->value());
                    }
                    else {
                        LOG_ERROR("Unexpected attribute for physics material. Found %s.", attr->name());
                        return false;
                    }
                }

                for (rapidxml::xml_node<> *child = node->first_node(); child; child = child->next_sibling("data", 0, false)) {
                    LOG_ERROR("Unexpected child of physics material definition. Found %s.", child->name());
                    return false;
                }
            }
            else {
                LOG_ERROR("Expecting physMat definition. Found %s.", node->name());
                return false;
            }
        }

        return true;
    };

    if(parsePhysMat(&xmlDoc)) {
        delete[] textBuffer;

        m_material = m_loader->getPhysics()->createMaterial(staticFriction, dynamicFriction, restitution);

        if(!m_material) {
            LOG_FATAL_ERROR("Failed to create physics material");
        }

        m_state = RES_LOADED;
    }
    else {
        LOG_ERROR("Error parsing physics material file %s.", m_loadArgs.c_str());
        delete[] textBuffer;        
        m_state = RES_UNLOADED;
    }
}
}