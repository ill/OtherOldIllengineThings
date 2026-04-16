#include <rapidxml.hpp>

#include "Theme.h"

#include "../../../illFramework/Logging/logging.h"
#include "../../../illFramework/FileSystem/FileSystem.h"
#include "../../../illFramework/FileSystem/File.h"
#include "../../../illFramework/Util/util.h"

namespace Coma {

void Theme::unload() {
    if(m_state == RES_LOADING) {
        LOG_FATAL_ERROR("Attempting to unload theme while it's loading");
    }

    if(m_state == RES_UNINITIALIZED || m_state == RES_UNLOADED) {
        return;
    }
    
    m_objectDefinition.reset();

    m_state = RES_UNLOADED;
}

const std::string THEME_TOK("theme");
const std::string NAME_TOK("name");
const std::string OBJ_TOK("baseObjDef");

void Theme::reload(Engine * loader) {
    unload();

    m_state = RES_LOADING;

    m_loader = loader;

    illFileSystem::File * openFile = illFileSystem::fileSystem->openRead(m_loadArgs.c_str());
    size_t size = openFile->getSize();

    char * textBuffer = new char[size + 1];
    openFile->read(textBuffer, size);
    delete openFile;
    textBuffer[size] = 0;

    rapidxml::xml_document<> xmlDoc;
    xmlDoc.parse<0>(textBuffer);
    
    auto parseTheme = [&] (rapidxml::xml_document<> * xmlDoc) {
        bool themeDefined = false;
        bool baseObjDefDefined = false;

        for(rapidxml::xml_node<> * node = xmlDoc->first_node(); node; node = node->next_sibling()) {
            if(rapidxml::internal::compare(node->name(), node->name_size(), THEME_TOK.c_str(), THEME_TOK.length(), false)) {
                if(themeDefined) {
                    LOG_ERROR("Theme already defined.");
                    return false;
                }

                themeDefined = true;

                bool nameDefined = false;

                for(rapidxml::xml_attribute<> * attr = node->first_attribute(); attr; attr = attr->next_attribute()) {
                    if(rapidxml::internal::compare(attr->name(), attr->name_size(), NAME_TOK.c_str(), NAME_TOK.length(), false)) {
                        if(nameDefined) {
                            LOG_ERROR("Theme name already defined.");
                            return false;
                        }

                        nameDefined = true;
                        m_name.assign(attr->value());
                    }
                    else if(rapidxml::internal::compare(attr->name(), attr->name_size(), OBJ_TOK.c_str(), OBJ_TOK.length(), false)) {
                        if(baseObjDefDefined) {
                            LOG_ERROR("Theme baseObjDef already defined.");
                            return false;
                        }

                        baseObjDefDefined = true;

                        if(!illFileSystem::fileSystem->fileExists(attr->value())) {
                            LOG_ERROR("Object path %s does not exist.");
                            return false;
                        }

                        m_objectDefinitionIndex = m_loader->m_objectDefinitionManager->getIdForLoadArgs(attr->value());
                        m_objectDefinition = m_loader->m_objectDefinitionManager->getResource(m_objectDefinitionIndex);
                    }
                    else {
                        LOG_ERROR("Unexpected attribute for theme. Found %s.", attr->name());
                        return false;
                    }
                }

                for (rapidxml::xml_node<> *child = node->first_node(); child; child = child->next_sibling("data", 0, false)) {
                    LOG_ERROR("Unexpected child of object definition. Found %s.", child->name());
                    return false;
                }
            }
            else {
                LOG_ERROR("Expecting theme definition. Found %s.", node->name());
                return false;
            }
        }

        return true;
    };

    if(parseTheme(&xmlDoc)) {
        delete[] textBuffer;

        //now load all objects to get the door data
        for(size_t objectInd = 0; objectInd < m_objectDefinition->getObjects().size(); objectInd++) {
            const ObjectInfo& objInfo = m_objectDefinition->getObjects()[objectInd];

            if(objInfo.m_objectType != ObjectInfo::ObjectType::OBJ_DAT) {
                LOG_ERROR("Only Object Data files should be used in themes so that door data can be determined.  Ignoring the non-object data file.");
            }
            else {
                RefCountPtr<ObjectData> object = m_loader->m_objectDataManager->getResource(objInfo.m_objectIndex);

                auto buckets = object->getDoors().getBuckets();

                for(size_t doorInd = 0; doorInd < buckets.size(); doorInd++) {
                    auto doorData = static_cast<ObjectData::DoorSlotEntity *>(object->getEntities()[buckets[doorInd].m_result])->m_doorData;

                    for(auto doorDataIter = doorData.begin(); doorDataIter != doorData.end(); doorDataIter++) {
                        const std::string& doorSizeName = doorDataIter->first;

                        m_doorSizeMap[doorSizeName].preAddResult(m_objectDefinition->getObjectBuckets().getBucketProbability(objectInd), objectInd);
                    }
                }
            }
        }

        //normalize all buckets
        for(auto bucketIter = m_doorSizeMap.begin(); bucketIter != m_doorSizeMap.end(); bucketIter++) {
            bucketIter->second.normalizeBuckets();
        }
        
        m_state = RES_LOADED;
    }
    else {
        LOG_ERROR("Error parsing theme file %s.", m_loadArgs.c_str());
        delete[] textBuffer;        
        m_state = RES_UNLOADED;
    }
}

}