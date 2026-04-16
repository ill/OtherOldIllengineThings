#include "ObjectData.h"

#include "../../../illFramework/Logging/logging.h"
#include "../../../illFramework/FileSystem/FileSystem.h"
#include "../../../illFramework/FileSystem/File.h"
#include "../../../illFramework/Util/util.h"

namespace Coma {
void ObjectData::unload() {
    if(m_state == RES_LOADING) {
        LOG_FATAL_ERROR("Attempting to unload object data while it's loading");
    }

    if(m_state == RES_UNINITIALIZED || m_state == RES_UNLOADED) {
        return;
    }

    for(size_t entInd = 0; entInd < m_entities.size(); entInd++) {
        delete m_entities[entInd];
    }

    m_state = RES_UNLOADED;
}

void ObjectData::reload(Engine * loader) {
    unload();

    m_state = RES_LOADING;

    m_loader = loader;

    illFileSystem::File * openFile = illFileSystem::fileSystem->openRead(m_loadArgs.c_str());
    size_t size = openFile->getSize();

    char * textBuffer = new char[size + 1];
    openFile->read(textBuffer, size);
    delete openFile;
    textBuffer[size] = 0;

    //TODO: redo the format later to not be a peice of garbage
    std::stringstream objStream(textBuffer);

    //number of entities
    size_t numEntities;
    objStream >> numEntities;
    m_entities.resize(numEntities);

    size_t currEntity = 0;

    while(!objStream.eof()) {
        std::string strToken;

        //object name
        objStream >> strToken;

        if(strToken.compare("mesh") == 0) {
            MeshEntity * entity = new MeshEntity();
            m_entities[currEntity++] = entity;

            //read the 4x4 transform                
            for(unsigned int row = 0; row < 4; row++) {
                for(unsigned int column = 0; column < 4; column++) {
                    objStream >> entity->m_transform[column][row];
                }
            }

            //path to mesh file
            objStream >> strToken;            
            entity->m_meshId = m_loader->m_meshManager->getIdForLoadArgs(strToken);

            //read number of materials
            int numMat;
            objStream >> numMat;

            entity->m_materialIds.resize(numMat);

            //read material names
            for(int mat = 0; mat < numMat; mat++) {
                std::string matName;
                objStream >> matName;

                entity->m_materialIds[mat] = m_loader->m_materialManager->getIdForLoadArgs(strToken);
            }
        }
        else if(strToken.compare("physics") == 0) {
            PhysicsEntity * entity = new PhysicsEntity();
            m_entities[currEntity++] = entity;

            //read the 4x4 transform                
            for(unsigned int row = 0; row < 4; row++) {
                for(unsigned int column = 0; column < 4; column++) {
                    objStream >> entity->m_transform[column][row];
                }
            }

            //path to physics geometry file
            objStream >> strToken;
            entity->m_physicsId = m_loader->m_physicsGeometryManager->getIdForLoadArgs(strToken);

            //read number of materials
            int numMat;
            objStream >> numMat;

            entity->m_materialIds.resize(numMat);

            //read material names
            for(int mat = 0; mat < numMat; mat++) {
                std::string matName;
                objStream >> matName;

                entity->m_materialIds[mat] = m_loader->m_physicsMaterialManager->getIdForLoadArgs(strToken);
            }
        }
        else if(strToken.compare("intersect") == 0) {
            IntersectEntity * entity = new IntersectEntity();
            m_entities[currEntity++] = entity;

            //read the 4x4 transform                
            for(unsigned int row = 0; row < 4; row++) {
                for(unsigned int column = 0; column < 4; column++) {
                    objStream >> entity->m_transform[column][row];
                }
            }

            //path to physics geometry file
            objStream >> strToken;
            entity->m_physicsId = m_loader->m_physicsGeometryManager->getIdForLoadArgs(strToken);
        }
        else if(strToken.compare("slot") == 0) {
            ObjectSlotEntity * entity = new ObjectSlotEntity();
            m_entities[currEntity++] = entity;

            //read the 4x4 transform                
            for(unsigned int row = 0; row < 4; row++) {
                for(unsigned int column = 0; column < 4; column++) {
                    objStream >> entity->m_transform[column][row];
                }
            }

            //objdat or objdef
            objStream >> strToken;

            if(strToken.compare("objDef") == 0) {
                entity->m_objectInfo.m_objectType = ObjectInfo::ObjectType::OBJ_DEF;
            }
            else if(strToken.compare("objDat") == 0) {
                entity->m_objectInfo.m_objectType = ObjectInfo::ObjectType::OBJ_DAT;
            }

            //path to object file
            objStream >> strToken;

            switch(entity->m_objectInfo.m_objectType) {
            case ObjectInfo::ObjectType::OBJ_DEF:
                entity->m_objectInfo.m_objectIndex = m_loader->m_objectDefinitionManager->getIdForLoadArgs(strToken);
                break;

            case ObjectInfo::ObjectType::OBJ_DAT:
                entity->m_objectInfo.m_objectIndex = m_loader->m_objectDataManager->getIdForLoadArgs(strToken);
                break;
            }

            //similarity id
            int id;
            objStream >> id;
            m_objectLookup.m_similarityLookup[id].push_back(currEntity - 1);

            //symmetry id
            objStream >> id;
            m_objectLookup.m_symmetryLookup[id].push_back(currEntity - 1);
        }
        else if(strToken.compare("door") == 0) {
            DoorSlotEntity * entity = new DoorSlotEntity();
            m_entities[currEntity++] = entity;

            //read the 4x4 transform                
            for(unsigned int row = 0; row < 4; row++) {
                for(unsigned int column = 0; column < 4; column++) {
                    objStream >> entity->m_transform[column][row];
                }
            }

            //how many door sizes
            int doorSizes;
            objStream >> doorSizes;

            for(int doorSize = 0; doorSize < doorSizes; doorSize++) {
                //door size name
                objStream >> strToken;

                std::map<std::string, ObjectInfo>& objInfos = entity->m_doorData[strToken];
                
                int doorNames;
                objStream >> doorNames;
                
                for(int doorName = 0; doorName < doorNames; doorName++) {
                    //door name
                    std::string name;
                    objStream >> name;

                    //objdat or objdef
                    objStream >> strToken;

                    ObjectInfo& objInfo = objInfos[name];

                    if(strToken.compare("objDef") == 0) {
                        objInfo.m_objectType = ObjectInfo::ObjectType::OBJ_DEF;
                    }
                    else if(strToken.compare("objDat") == 0) {
                        objInfo.m_objectType = ObjectInfo::ObjectType::OBJ_DAT;
                    }

                    //path to object file
                    objStream >> strToken;

                    switch(objInfos[name].m_objectType) {
                    case ObjectInfo::ObjectType::OBJ_DEF:
                        objInfo.m_objectIndex = m_loader->m_objectDefinitionManager->getIdForLoadArgs(strToken);
                        break;

                    case ObjectInfo::ObjectType::OBJ_DAT:
                        objInfo.m_objectIndex = m_loader->m_objectDataManager->getIdForLoadArgs(strToken);
                        break;
                    }
                }
            }

            //similarity id
            int id;
            objStream >> id;
            m_doorLookup.m_similarityLookup[id].push_back(currEntity - 1);

            //symmetry id
            objStream >> id;
            m_doorLookup.m_symmetryLookup[id].push_back(currEntity - 1);
        }
    }

    m_state = RES_LOADED;
}
}