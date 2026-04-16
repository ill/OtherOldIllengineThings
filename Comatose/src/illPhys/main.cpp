#include <fstream>
#include <map>
#include <vector>
#include "../illFramework/PhysX/PhysXApi.h"

#include "../illFramework/Logging/SerialLogger.h"

#include "../illFramework/Logging/logging.h"
#include "../illFramework/Logging/StdioLogger.h"

#include "../illFramework/FileSystem/Stdio/StdioFileSystem.h"
#include "../illFramework/FileSystem/File.h"

#include "../illFramework/PhysX/PhysXApi.h"
#include "../illFramework/PhysX/physXUtil.h"

#include "../illFramework/Util/util.h"

#include "../illFramework/Math/geomUtil.h"

illLogging::Logger * illLogging::logger;
illFileSystem::FileSystem * illFileSystem::fileSystem;

const uint64_t PHYS_MAGIC = 0x494C4C5048595330;	//ILLPHYS0 in big endian 64 bit

struct Shape {
    enum class Type {
        SPHERE,
        CAPSULE,
        BOX,
        TRIANGLE_MESH,
        CONVEX_MESH
    };

    Shape(Type type)
        : m_type(type)
    {}

    Type m_type;
    physx::PxU32 m_selfGroups;
    physx::PxU32 m_collisionGroups;
};

struct SphereInfo : public Shape {
    SphereInfo() 
        : Shape(Type::SPHERE)
    {}

    physx::PxReal m_radius;
    physx::PxVec3 m_positionOffset;
};

struct BoxInfo : public Shape {
    BoxInfo() 
        : Shape(Type::BOX)
    {}

    physx::PxVec3 m_halfExtents;
    physx::PxVec3 m_positionOffset;
    physx::PxQuat m_rotationOffset;
};

struct CapsuleInfo : public Shape {
    CapsuleInfo() 
        : Shape(Type::CAPSULE)
    {}

    physx::PxReal m_radius;
    physx::PxReal m_halfHeight;
    physx::PxVec3 m_positionOffset;
    physx::PxQuat m_rotationOffset;
};

struct CookedPxData {
    void * m_cookedData;
    size_t m_dataSize;
    Shape::Type m_type;
};

struct TriangleMeshInfo : public Shape {
    TriangleMeshInfo() 
        : Shape(Type::TRIANGLE_MESH)
    {}
        
    size_t m_meshDataIndex;
    physx::PxVec3 m_positionOffset;
    physx::PxQuat m_rotationOffset;
    physx::PxVec3 m_scaleOffset;
};

struct ConvexMeshInfo : public Shape {
    ConvexMeshInfo() 
        : Shape(Type::CONVEX_MESH)
    {}

    size_t m_meshDataIndex;
    physx::PxVec3 m_positionOffset;
    physx::PxQuat m_rotationOffset;
    physx::PxVec3 m_scaleOffset;
};

inline void readVec3(std::istream& in, physx::PxVec3& vec) {
    in >> vec.x;
    in >> vec.y;
    in >> vec.z;
}

inline void readQuat(std::istream& in, physx::PxQuat& quat) {
    in >> quat.x;
    in >> quat.y;
    in >> quat.z;
    in >> quat.w;
}

void parsePhysicsGroup(std::istream& in, physx::PxU32& selfGroups, physx::PxU32& collisionGroups) {
    selfGroups = 0;
    collisionGroups = 0;
    
    std::string strToken;
    in >> strToken;

    //read number of groups
    int groups;
    in >> groups;

    for(int group = 0; group < groups; group++) {
        in >> strToken;

        if(strToken.compare("pi_generic") == 0) {
            selfGroups |= maskBit((uint32_t) PhysicsType::GENERIC);
        }
        else if(strToken.compare("pi_solid") == 0) {
            selfGroups |= maskBit((uint32_t) PhysicsType::SOLID);
        }
        else if(strToken.compare("pi_item") == 0) {
            selfGroups |= maskBit((uint32_t) PhysicsType::ITEM);
        }
        else if(strToken.compare("pi_ragdoll") == 0) {
            selfGroups |= maskBit((uint32_t) PhysicsType::RAGDOLL);
        }
        else if(strToken.compare("pi_character") == 0) {
            selfGroups |= maskBit((uint32_t) PhysicsType::CHARACTER);
        }
        else if(strToken.compare("pi_projectile") == 0) {
            selfGroups |= maskBit((uint32_t) PhysicsType::PROJECTILE);
        }
        else if(strToken.compare("pi_debris") == 0) {
            selfGroups |= maskBit((uint32_t) PhysicsType::DEBRIS);
        }
        else if(strToken.compare("pi_room") == 0) {
            selfGroups |= maskBit((uint32_t) PhysicsType::GEN_ROOM);
        }
        else if(strToken.compare("pi_decoration") == 0) {
            selfGroups |= maskBit((uint32_t) PhysicsType::GEN_DECORATION);
        }

        else if(strToken.compare("pc_generic") == 0) {
            collisionGroups |= maskBit((uint32_t) PhysicsType::GENERIC);
        }
        else if(strToken.compare("pc_solid") == 0) {
            collisionGroups |= maskBit((uint32_t) PhysicsType::SOLID);
        }
        else if(strToken.compare("pc_item") == 0) {
            collisionGroups |= maskBit((uint32_t) PhysicsType::ITEM);
        }
        else if(strToken.compare("pc_ragdoll") == 0) {
            collisionGroups |= maskBit((uint32_t) PhysicsType::RAGDOLL);
        }
        else if(strToken.compare("pc_character") == 0) {
            collisionGroups |= maskBit((uint32_t) PhysicsType::CHARACTER);
        }
        else if(strToken.compare("pc_projectile") == 0) {
            collisionGroups |= maskBit((uint32_t) PhysicsType::PROJECTILE);
        }
        else if(strToken.compare("pc_debris") == 0) {
            collisionGroups |= maskBit((uint32_t) PhysicsType::DEBRIS);
        }
        else if(strToken.compare("pc_room") == 0) {
            selfGroups |= maskBit((uint32_t) PhysicsType::GEN_ROOM);
        }
        else if(strToken.compare("pc_decoration") == 0) {
            selfGroups |= maskBit((uint32_t) PhysicsType::GEN_DECORATION);
        }
    }
}

int main(int argc, const char ** argv) {
    //init loggers
    illLogging::logger = new illLogging::SerialLogger();    
    illLogging::logger->addLogDestination(new illLogging::StdioLogger());

    LOGGER_BEGIN_CATCH

    //init file system
    illFileSystem::fileSystem = new illFileSystem::StdioFileSystem();
    
    //init physX for cooking
    illPhysX::PhysXApi physXApi;
    physXApi.init();

    if(argc != 3) {
        LOG_INFO("Expected usage: %s <input file> <output file>", argv[0]);
    }

    const char * inPath = argv[1];
    const char * outPath = argv[2];

    std::ifstream inFile(inPath);

    std::vector<CookedPxData> m_cookedConvexes;
    std::vector<CookedPxData> m_cookedMeshes;
    std::map<std::string, std::vector<Shape *>> m_boneShapes;
        
    //read mesh datas
    std::string strToken;
    inFile >> strToken;

    size_t numMeshDatas;
    inFile >> numMeshDatas;

    for(size_t meshData = 0; meshData < numMeshDatas; meshData++) {
        //read mesh type
        inFile >> strToken;

        inFile >> strToken;

        size_t numVertices;
        inFile >> numVertices;
            
        if(numVertices < 3) {
            LOG_FATAL_ERROR("Convex Mesh Doesn't Have At least 3 vertices");
        }

        physx::PxVec3 * positions = new physx::PxVec3[numVertices];

        for(size_t vertex = 0; vertex < numVertices; vertex++) {
            for(size_t comp = 0; comp < 3; comp++) {
                inFile >> positions[vertex][comp];
            }
        }
            
        physx::PxConvexMeshDesc meshDesc;

        meshDesc.points.count = numVertices;
        meshDesc.points.stride = sizeof(physx::PxVec3);
        meshDesc.points.data = positions;
        meshDesc.flags = physx::PxConvexFlag::eCOMPUTE_CONVEX;

        physx::PxDefaultMemoryOutputStream * writeBuffer = new physx::PxDefaultMemoryOutputStream();
        if(!physXApi.getCooking()->cookConvexMesh(meshDesc, *writeBuffer)) {
            LOG_FATAL_ERROR("Failed to cook mesh");
        }

        m_cookedConvexes.emplace_back();
        m_cookedConvexes.back().m_cookedData = writeBuffer->getData();
        m_cookedConvexes.back().m_dataSize = writeBuffer->getSize();
        m_cookedConvexes.back().m_type = Shape::Type::CONVEX_MESH;

        delete[] positions;
    }

    inFile >> strToken;
    inFile >> numMeshDatas;

    for(size_t meshData = 0; meshData < numMeshDatas; meshData++) {
        TriangleMeshInfo * shapeInfo = new TriangleMeshInfo();
            
        inFile >> strToken;

        inFile >> strToken;
        size_t numVertices;
        inFile >> numVertices;

        inFile >> strToken;
        size_t numIndices;
        inFile >> numIndices;

        inFile >> strToken;
        size_t numMaterials;
        inFile >> numMaterials;

        if(numIndices % 3 != 0) {
            LOG_FATAL_ERROR("Triangle Mesh doesn't have multiple of 3 indices");
        }

        physx::PxTriangleMeshDesc meshDesc;

        physx::PxVec3 * positions = new physx::PxVec3[numVertices];
        physx::PxU32 * indices = new physx::PxU32[numIndices];

        size_t numFaces = numIndices / 3;

        meshDesc.materialIndices.stride = sizeof(physx::PxMaterialTableIndex);
        meshDesc.materialIndices.data = numMaterials == 0 
            ? NULL
            : new physx::PxMaterialTableIndex[numFaces];

        for(size_t vertex = 0; vertex < numVertices; vertex++) {
            for(size_t comp = 0; comp < 3; comp++) {
                inFile >> positions[vertex][comp];
            }
        }

        for(size_t index = 0; index < numIndices; index++) {
            inFile >> indices[index];
        }

        if(numMaterials > 0) {
            for(size_t index = 0; index < numFaces; index++) {
                inFile >> ((physx::PxMaterialTableIndex *)meshDesc.materialIndices.data)[index];
            }
        }

        meshDesc.points.count = numVertices;
        meshDesc.points.stride = sizeof(physx::PxVec3);
        meshDesc.points.data = positions;

        meshDesc.triangles.count = numFaces;
        meshDesc.triangles.stride = 3 * sizeof(physx::PxU32);
        meshDesc.triangles.data = indices;
            
        physx::PxDefaultMemoryOutputStream * writeBuffer = new physx::PxDefaultMemoryOutputStream();
        if(!physXApi.getCooking()->cookTriangleMesh(meshDesc, *writeBuffer)) {
            LOG_FATAL_ERROR("Failed to cook mesh");
        }

        m_cookedMeshes.emplace_back();
        m_cookedMeshes.back().m_cookedData = writeBuffer->getData();
        m_cookedMeshes.back().m_dataSize = writeBuffer->getSize();
        m_cookedMeshes.back().m_type = Shape::Type::TRIANGLE_MESH;
            
        delete[] positions;
        delete[] indices;
        delete[] meshDesc.materialIndices.data;
        meshDesc.materialIndices.data = NULL;
    }

    //read shapes
    while(inFile.good()) {
        std::string shapeType;
        inFile >> shapeType;

        if(shapeType.compare("Sphere") == 0) {
            SphereInfo * shapeInfo = new SphereInfo();

            inFile >> shapeType;    //eat the string position
            readVec3(inFile, shapeInfo->m_positionOffset);

            inFile >> shapeType;    //eat the string radius            
            inFile >> shapeInfo->m_radius;

            parsePhysicsGroup(inFile, shapeInfo->m_selfGroups, shapeInfo->m_collisionGroups);

            m_boneShapes[""].push_back(shapeInfo);
        }
        else if(shapeType.compare("Box") == 0) {
            BoxInfo * shapeInfo = new BoxInfo();

            inFile >> shapeType;    //eat the string position
            readVec3(inFile, shapeInfo->m_positionOffset);

            inFile >> shapeType;    //eat the string rotation
            readQuat(inFile, shapeInfo->m_rotationOffset);

            inFile >> shapeType;    //eat the string halfExtents            
            readVec3(inFile, shapeInfo->m_halfExtents);

            parsePhysicsGroup(inFile, shapeInfo->m_selfGroups, shapeInfo->m_collisionGroups);

            m_boneShapes[""].push_back(shapeInfo);
        }
        else if(shapeType.compare("Capsule") == 0) {
            CapsuleInfo * shapeInfo = new CapsuleInfo();
            
            inFile >> shapeType;    //eat the string position
            readVec3(inFile, shapeInfo->m_positionOffset);

            inFile >> shapeType;    //eat the string rotation
            readQuat(inFile, shapeInfo->m_rotationOffset);

            //rotate the capsule sideways for PhysX
            //shapeInfo->m_rotationOffset *= physx::PxQuat(physx::PxHalfPi, physx::PxVec3(0.0f, 0.0f, 1.0f));

            inFile >> shapeType;    //eat the string radius            
            inFile >> shapeInfo->m_radius;

            inFile >> shapeType;    //eat the string height            
            inFile >> shapeInfo->m_halfHeight;

            parsePhysicsGroup(inFile, shapeInfo->m_selfGroups, shapeInfo->m_collisionGroups);

            m_boneShapes[""].push_back(shapeInfo);
        }
        else if(shapeType.compare("Mesh") == 0) {
            TriangleMeshInfo * shapeInfo = new TriangleMeshInfo();

            inFile >> shapeType;    //eat the string position
            readVec3(inFile, shapeInfo->m_positionOffset);

            inFile >> shapeType;    //eat the string rotation
            readQuat(inFile, shapeInfo->m_rotationOffset);

            inFile >> shapeType;    //eat the string scale
            readVec3(inFile, shapeInfo->m_scaleOffset);
            
            inFile >> shapeType;    //eat the string dataIndex            
            inFile >> shapeInfo->m_meshDataIndex;

            parsePhysicsGroup(inFile, shapeInfo->m_selfGroups, shapeInfo->m_collisionGroups);

            if(shapeInfo->m_selfGroups & (physx::PxU32)PhysicsType::GEN_ROOM 
                || shapeInfo->m_selfGroups & (physx::PxU32)PhysicsType::GEN_DECORATION) {
                LOG_FATAL_ERROR("Triangle mesh can't be used for GEN_ROOM or GEN_DECORATION collision groups");
            }

            m_boneShapes[""].push_back(shapeInfo);
        }
        else if(shapeType.compare("ConvexHull") == 0) {
            ConvexMeshInfo * shapeInfo = new ConvexMeshInfo();

            inFile >> shapeType;    //eat the string position
            readVec3(inFile, shapeInfo->m_positionOffset);

            inFile >> shapeType;    //eat the string rotation
            readQuat(inFile, shapeInfo->m_rotationOffset);

            inFile >> shapeType;    //eat the string scale
            readVec3(inFile, shapeInfo->m_scaleOffset);
            
            inFile >> shapeType;    //eat the string dataIndex            
            inFile >> shapeInfo->m_meshDataIndex;

            parsePhysicsGroup(inFile, shapeInfo->m_selfGroups, shapeInfo->m_collisionGroups);

            m_boneShapes[""].push_back(shapeInfo);
        }
    }

    illFileSystem::File * outFile = illFileSystem::fileSystem->openWrite(outPath);

    outFile->writeB64(PHYS_MAGIC);

    //number of cooked convexes
    {
        uint16_t numShapes = (uint16_t) m_cookedConvexes.size();
        outFile->writeL16(numShapes);
    }

    //number of cooked meshes
    {
        uint16_t numShapes = (uint16_t) m_cookedMeshes.size();
        outFile->writeL16(numShapes);
    }

    //number of bones
    {
        uint16_t numBones = (uint16_t) m_boneShapes.size();
        outFile->writeL16(numBones);
    }

    for(size_t shape = 0; shape < m_cookedConvexes.size(); shape++) {
        outFile->write(m_cookedConvexes[shape].m_cookedData, m_cookedConvexes[shape].m_dataSize);
    }

    for(size_t shape = 0; shape < m_cookedMeshes.size(); shape++) {
        outFile->write(m_cookedMeshes[shape].m_cookedData, m_cookedMeshes[shape].m_dataSize);
    }

    //write transforms
    for(auto boneIter = m_boneShapes.begin(); boneIter != m_boneShapes.end(); boneIter++) {
        //write bone index
        uint16_t boneIndex = 0;     //hardcoded for now until I start working with bones more, later map bone name to bone index in provided skeleton
        outFile->writeL16(boneIndex);

        //write number of geometry objects for bone
        uint16_t numObjects = boneIter->second.size();
        outFile->writeL16(numObjects);
        
        for(auto objectIter = boneIter->second.begin(); objectIter != boneIter->second.end(); objectIter++) {
            auto object = *objectIter;

            outFile->write8((uint8_t)object->m_type);

            switch(object->m_type) {
            case Shape::Type::SPHERE:
                outFile->writeLF(static_cast<SphereInfo *>(object)->m_positionOffset.x);
                outFile->writeLF(static_cast<SphereInfo *>(object)->m_positionOffset.y);
                outFile->writeLF(static_cast<SphereInfo *>(object)->m_positionOffset.z);

                outFile->writeLF(static_cast<SphereInfo *>(object)->m_radius);

                outFile->writeL32(object->m_selfGroups);
                outFile->writeL32(object->m_collisionGroups);
                break;

            case Shape::Type::CAPSULE:                
                outFile->writeLF(static_cast<CapsuleInfo *>(object)->m_positionOffset.x);
                outFile->writeLF(static_cast<CapsuleInfo *>(object)->m_positionOffset.y);
                outFile->writeLF(static_cast<CapsuleInfo *>(object)->m_positionOffset.z);
                                
                outFile->writeLF(static_cast<CapsuleInfo *>(object)->m_rotationOffset.x);
                outFile->writeLF(static_cast<CapsuleInfo *>(object)->m_rotationOffset.y);
                outFile->writeLF(static_cast<CapsuleInfo *>(object)->m_rotationOffset.z);
                outFile->writeLF(static_cast<CapsuleInfo *>(object)->m_rotationOffset.w);

                outFile->writeLF(static_cast<CapsuleInfo *>(object)->m_radius);

                outFile->writeLF(static_cast<CapsuleInfo *>(object)->m_halfHeight);

                outFile->writeL32(object->m_selfGroups);
                outFile->writeL32(object->m_collisionGroups);
                break;

            case Shape::Type::BOX:
                outFile->writeLF(static_cast<BoxInfo *>(object)->m_positionOffset.x);
                outFile->writeLF(static_cast<BoxInfo *>(object)->m_positionOffset.y);
                outFile->writeLF(static_cast<BoxInfo *>(object)->m_positionOffset.z);

                outFile->writeLF(static_cast<BoxInfo *>(object)->m_rotationOffset.x);
                outFile->writeLF(static_cast<BoxInfo *>(object)->m_rotationOffset.y);
                outFile->writeLF(static_cast<BoxInfo *>(object)->m_rotationOffset.z);
                outFile->writeLF(static_cast<BoxInfo *>(object)->m_rotationOffset.w);

                outFile->writeLF(static_cast<BoxInfo *>(object)->m_halfExtents.x);
                outFile->writeLF(static_cast<BoxInfo *>(object)->m_halfExtents.y);
                outFile->writeLF(static_cast<BoxInfo *>(object)->m_halfExtents.z);

                outFile->writeL32(object->m_selfGroups);
                outFile->writeL32(object->m_collisionGroups);
                break;

            case Shape::Type::TRIANGLE_MESH:
                outFile->writeLF(static_cast<TriangleMeshInfo *>(object)->m_positionOffset.x);
                outFile->writeLF(static_cast<TriangleMeshInfo *>(object)->m_positionOffset.y);
                outFile->writeLF(static_cast<TriangleMeshInfo *>(object)->m_positionOffset.z);

                outFile->writeLF(static_cast<TriangleMeshInfo *>(object)->m_rotationOffset.x);
                outFile->writeLF(static_cast<TriangleMeshInfo *>(object)->m_rotationOffset.y);
                outFile->writeLF(static_cast<TriangleMeshInfo *>(object)->m_rotationOffset.z);
                outFile->writeLF(static_cast<TriangleMeshInfo *>(object)->m_rotationOffset.w);

                outFile->writeLF(static_cast<TriangleMeshInfo *>(object)->m_scaleOffset.x);
                outFile->writeLF(static_cast<TriangleMeshInfo *>(object)->m_scaleOffset.y);
                outFile->writeLF(static_cast<TriangleMeshInfo *>(object)->m_scaleOffset.z);

                outFile->write8((uint8_t) static_cast<TriangleMeshInfo *>(object)->m_meshDataIndex);

                outFile->writeL32(object->m_selfGroups);
                outFile->writeL32(object->m_collisionGroups);

                break;

            case Shape::Type::CONVEX_MESH:
                outFile->writeLF(static_cast<ConvexMeshInfo *>(object)->m_positionOffset.x);
                outFile->writeLF(static_cast<ConvexMeshInfo *>(object)->m_positionOffset.y);
                outFile->writeLF(static_cast<ConvexMeshInfo *>(object)->m_positionOffset.z);

                outFile->writeLF(static_cast<ConvexMeshInfo *>(object)->m_rotationOffset.x);
                outFile->writeLF(static_cast<ConvexMeshInfo *>(object)->m_rotationOffset.y);
                outFile->writeLF(static_cast<ConvexMeshInfo *>(object)->m_rotationOffset.z);
                outFile->writeLF(static_cast<ConvexMeshInfo *>(object)->m_rotationOffset.w);

                outFile->writeLF(static_cast<ConvexMeshInfo *>(object)->m_scaleOffset.x);
                outFile->writeLF(static_cast<ConvexMeshInfo *>(object)->m_scaleOffset.y);
                outFile->writeLF(static_cast<ConvexMeshInfo *>(object)->m_scaleOffset.z);

                outFile->write8((uint8_t) static_cast<ConvexMeshInfo *>(object)->m_meshDataIndex);

                outFile->writeL32(object->m_selfGroups);
                outFile->writeL32(object->m_collisionGroups);
            }            
        }
    }

    delete outFile;

    LOGGER_END_CATCH(illLogging::logger)

    delete illLogging::logger;

    return 0;
}