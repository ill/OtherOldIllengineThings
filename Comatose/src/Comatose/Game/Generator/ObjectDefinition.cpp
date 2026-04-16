#include <rapidxml.hpp>

#include "ObjectDefinition.h"

#include "../../../illFramework/Logging/logging.h"
#include "../../../illFramework/FileSystem/FileSystem.h"
#include "../../../illFramework/FileSystem/File.h"
#include "../../../illFramework/Util/util.h"

namespace Coma {

void ObjectDefinition::unload() {
    if(m_state == RES_LOADING) {
        LOG_FATAL_ERROR("Attempting to unload object definition while it's loading");
    }

    if(m_state == RES_UNINITIALIZED || m_state == RES_UNLOADED) {
        return;
    }

    m_objects.clear();
    m_objectBuckets.clear();

    m_state = RES_UNLOADED;
}

const std::string OBJDEF_TOK("objDef");
const std::string OBJDAT_TOK("objDat");

const std::string NAME_TOK("name");
const std::string FORCE_CHOOSE_TOK("forceChoose");

const std::string PATH_TOK("path");
const std::string PROB_TOK("probability");

void ObjectDefinition::reload(Engine * loader) {
    unload();

    m_loader = loader;

    m_state = RES_LOADING;

    illFileSystem::File * openFile = illFileSystem::fileSystem->openRead(m_loadArgs.c_str());
    size_t size = openFile->getSize();

    char * textBuffer = new char[size + 1];
    openFile->read(textBuffer, size);
    delete openFile;
    textBuffer[size] = 0;

    rapidxml::xml_document<> xmlDoc;
    xmlDoc.parse<0>(textBuffer);
    
    auto parseObject = [&] (rapidxml::xml_node<> * node, ObjectInfo::ObjectType objectType) {
        bool pathDefined = false;
        bool probabilityDefined = false;
        
        glm::mediump_float prob = 1.0f;

        m_objects.emplace_back();
        ObjectInfo& objInfo = m_objects.back();

        objInfo.m_objectType = objectType;

        for(rapidxml::xml_attribute<> * attr = node->first_attribute(); attr; attr = attr->next_attribute()) {
            if(rapidxml::internal::compare(attr->name(), attr->name_size(), PATH_TOK.c_str(), PATH_TOK.length(), false)) {
                if(pathDefined) {
                    LOG_ERROR("Object path already defined.");
                    return false;
                }

                pathDefined = true;

                if(!illFileSystem::fileSystem->fileExists(attr->value())) {
                    LOG_ERROR("Object path %s does not exist.", attr->value());
                    return false;
                }

                switch(objectType) {
                case ObjectInfo::ObjectType::OBJ_DAT:
                    objInfo.m_objectIndex = m_loader->m_objectDataManager->getIdForLoadArgs(attr->value());
                    break;

                case ObjectInfo::ObjectType::OBJ_DEF:
                    objInfo.m_objectIndex = m_loader->m_objectDefinitionManager->getIdForLoadArgs(attr->value());
                    break;
                }
            }
            else if(rapidxml::internal::compare(attr->name(), attr->name_size(), PROB_TOK.c_str(), PROB_TOK.length(), false)) {
                if(probabilityDefined) {
                    LOG_ERROR("Object probability already defined.");
                    return false;
                }

                probabilityDefined = true;
                prob = fromString<glm::mediump_float>(attr->value());

                if(prob <= 0.0f) {
                    LOG_ERROR("Object probability defined as 0 or less. It must be positive.");
                    return false;
                }
            }
            else {
                LOG_ERROR("Unexpected attribute for object. Found %s.", attr->name());
                return false;
            }
        }
        
        for (rapidxml::xml_node<> *child = node->first_node(); child; child = child->next_sibling("data", 0, false)) {
            LOG_ERROR("Unexpected child of object definition. Found %s.", child->name());
            return false;
        }

        if(!pathDefined) {
            LOG_ERROR("Path is undefined for object.");
            return false;
        }

        m_objectBuckets.preAddResult(prob, m_objects.size() - 1);
        return true;
    };

    auto parseObjDef = [&] (rapidxml::xml_document<> * xmlDoc) {
        bool themeDefined = false;

        for(rapidxml::xml_node<> * node = xmlDoc->first_node(); node; node = node->next_sibling()) {
            if(rapidxml::internal::compare(node->name(), node->name_size(), OBJDEF_TOK.c_str(), OBJDEF_TOK.length(), false)) {
                if(themeDefined) {
                    LOG_ERROR("Objdef already defined.");
                    return false;
                }

                themeDefined = true;

                bool forceChooseDefined = false;
                bool nameDefined = false;

                for(rapidxml::xml_attribute<> * attr = node->first_attribute(); attr; attr = attr->next_attribute()) {
                    if(rapidxml::internal::compare(attr->name(), attr->name_size(), NAME_TOK.c_str(), NAME_TOK.length(), false)) {
                        if(nameDefined) {
                            LOG_ERROR("Objdef name already defined.");
                            return false;
                        }

                        nameDefined = true;
                        m_name.assign(attr->value());
                    }
                    else if(rapidxml::internal::compare(attr->name(), attr->name_size(), FORCE_CHOOSE_TOK.c_str(), FORCE_CHOOSE_TOK.length(), false)) {
                        if(forceChooseDefined) {
                            LOG_ERROR("ForceChoose already defined.");
                            return false;
                        }

                        forceChooseDefined = true;
                        m_forceChoose = fromString<bool>(attr->value());
                    }
                    else {
                        LOG_ERROR("Unexpected attribute for objdef. Found %s.", attr->name());
                        return false;
                    }
                }

                for(rapidxml::xml_node<> * child = node->first_node(); child; child = child->next_sibling()) {
                    if(rapidxml::internal::compare(child->name(), child->name_size(), OBJDEF_TOK.c_str(), OBJDEF_TOK.length(), false)) {
                        if(!parseObject(child, ObjectInfo::ObjectType::OBJ_DEF)) {
                            return false;
                        }
                    }
                    else if(rapidxml::internal::compare(child->name(), child->name_size(), OBJDAT_TOK.c_str(), OBJDAT_TOK.length(), false)) {
                        if(!parseObject(child, ObjectInfo::ObjectType::OBJ_DAT)) {
                            return false;
                        }
                    }
                    else {
                        LOG_ERROR("Expecting object definition. Found %s.", child->name());
                        return false;
                    }
                }
            }
            else {
                LOG_ERROR("Expecting objdef definition. Found %s.", node->name());
                return false;
            }
        }

        return true;
    };

    if(parseObjDef(&xmlDoc)) {
        m_objectBuckets.normalizeBuckets();

        delete[] textBuffer;
        m_state = RES_LOADED;
    }
    else {
        LOG_ERROR("Error parsing objdef file %s.", m_loadArgs.c_str());
        delete[] textBuffer;

        m_objects.clear();
        m_objectBuckets.clear();

        m_state = RES_UNLOADED;
    }
}

}