#include <sstream>
#include <new>

#include "PhysicsGeometry.h"

#include "../../FileSystem/FileSystem.h"
#include "../../FileSystem/File.h"
#include "../PhysXFileInputStream.h"
#include "../physXUtil.h"

const uint64_t PHYS_MAGIC = 0x494C4C5048595330;	//ILLPHYS0 in big endian 64 bit

enum class ShapeType {
    SPHERE,
    CAPSULE,
    BOX,
    TRIANGLE_MESH,
    CONVEX_MESH
};

namespace illPhysX {
void PhysicsGeometry::unload() {
    if(m_state == RES_LOADING) {
        LOG_FATAL_ERROR("Attempting to unload physics geometry while it's loading");
    }

    if(m_state == RES_UNINITIALIZED || m_state == RES_UNLOADED) {
        return;
    }

    for(size_t ind = 0; ind < m_convexMeshes.size(); ind++) {
        m_convexMeshes[ind].~PhysicsConvexMesh();
    }

    for(size_t ind = 0; ind < m_triangleMeshes.size(); ind++) {
        m_triangleMeshes[ind].~PhysicsTriangleMesh();
    }
    
    m_boneToGeometry.clear();

    m_state = RES_UNLOADED;
}

void PhysicsGeometry::reload(PhysXApi * backend) {
    unload();

    m_loader = backend;

    illFileSystem::File * openFile = illFileSystem::fileSystem->openRead(m_loadArgs.c_str());
	
	//read magic string
	{
		uint64_t magic;
		openFile->readB64(magic);

		if(magic != PHYS_MAGIC) {
			LOG_FATAL_ERROR("Not a valid ILLPHYS0 file.");      //TODO: make this not fatal somehow
		}
	}
    
    //read number of shapes
    {
        uint16_t numShapes;
        openFile->readL16(numShapes);
        m_convexMeshes.resize(numShapes);
    }

    {
        uint16_t numShapes;
        openFile->readL16(numShapes);
        m_triangleMeshes.resize(numShapes);
    }

    //read number of bones
    uint16_t numBones;
    openFile->readL16(numBones);

    //read convexes
    for(uint16_t shape = 0; shape < m_convexMeshes.size(); shape++) {
        new(&m_convexMeshes[shape]) illPhysX::PhysicsConvexMesh();
        m_convexMeshes[shape].loadInternalForStream(PhysXFileInputStream(openFile), m_loader);
    }

    //read triangle meshes
    for(uint16_t shape = 0; shape < m_triangleMeshes.size(); shape++) {
        new(&m_triangleMeshes[shape]) illPhysX::PhysicsTriangleMesh();
        m_triangleMeshes[shape].loadInternalForStream(PhysXFileInputStream(openFile), m_loader);
    }
    
    //read bone and transforms
    for(uint16_t bone = 0; bone < numBones; bone++) {
        //read bone index
        uint16_t boneIndex;
        openFile->readL16(boneIndex);

        //read number of geometry objects for bone
        uint16_t numObjects;
        openFile->readL16(numObjects);

        Array<GeometryTransform>& geomTransforms = m_boneToGeometry[boneIndex];
        geomTransforms.resize(numObjects);

        for(uint16_t object = 0; object < numObjects; object++) {
            ShapeType shapeType;

            //read shape type
            {
                uint8_t data;
                openFile->read8(data);

                shapeType = (ShapeType) data;
            }

            switch(shapeType) {
            case ShapeType::SPHERE:
                {
                    openFile->readLF(geomTransforms[object].m_offset.x);
                    openFile->readLF(geomTransforms[object].m_offset.y);
                    openFile->readLF(geomTransforms[object].m_offset.z);

                    geomTransforms[object].m_rotation = physx::PxQuat::createIdentity();

                    float radius;
                    openFile->readLF(radius);

                    geomTransforms[object].m_geometry = new physx::PxSphereGeometry((physx::PxReal) radius);

                    uint32_t selfGroups;
                    uint32_t collisionGroups;

                    openFile->readL32(selfGroups);
                    openFile->readL32(collisionGroups);

                    geomTransforms[object].m_collisionMask = createGroupsMask(selfGroups, collisionGroups);
                }
                break;

            case ShapeType::CAPSULE:
                {
                    openFile->readLF(geomTransforms[object].m_offset.x);
                    openFile->readLF(geomTransforms[object].m_offset.y);
                    openFile->readLF(geomTransforms[object].m_offset.z);

                    openFile->readLF(geomTransforms[object].m_rotation.x);
                    openFile->readLF(geomTransforms[object].m_rotation.y);
                    openFile->readLF(geomTransforms[object].m_rotation.z);
                    openFile->readLF(geomTransforms[object].m_rotation.w);

                    float radius;
                    openFile->readLF(radius);

                    float halfHeight;
                    openFile->readLF(halfHeight);

                    geomTransforms[object].m_geometry = new physx::PxCapsuleGeometry((physx::PxReal) radius, (physx::PxReal) halfHeight);

                    uint32_t selfGroups;
                    uint32_t collisionGroups;

                    openFile->readL32(selfGroups);
                    openFile->readL32(collisionGroups);

                    geomTransforms[object].m_collisionMask = createGroupsMask(selfGroups, collisionGroups);
                }
                break;

            case ShapeType::BOX:
                {
                    openFile->readLF(geomTransforms[object].m_offset.x);
                    openFile->readLF(geomTransforms[object].m_offset.y);
                    openFile->readLF(geomTransforms[object].m_offset.z);

                    openFile->readLF(geomTransforms[object].m_rotation.x);
                    openFile->readLF(geomTransforms[object].m_rotation.y);
                    openFile->readLF(geomTransforms[object].m_rotation.z);
                    openFile->readLF(geomTransforms[object].m_rotation.w);

                    float x, y, z;
                    openFile->readLF(x);
                    openFile->readLF(y);
                    openFile->readLF(z);

                    geomTransforms[object].m_geometry = new physx::PxBoxGeometry((physx::PxReal) x, (physx::PxReal) y, (physx::PxReal) z);

                    uint32_t selfGroups;
                    uint32_t collisionGroups;

                    openFile->readL32(selfGroups);
                    openFile->readL32(collisionGroups);

                    geomTransforms[object].m_collisionMask = createGroupsMask(selfGroups, collisionGroups);
                }
                break;

            case ShapeType::TRIANGLE_MESH:
                {
                    openFile->readLF(geomTransforms[object].m_offset.x);
                    openFile->readLF(geomTransforms[object].m_offset.y);
                    openFile->readLF(geomTransforms[object].m_offset.z);

                    openFile->readLF(geomTransforms[object].m_rotation.x);
                    openFile->readLF(geomTransforms[object].m_rotation.y);
                    openFile->readLF(geomTransforms[object].m_rotation.z);
                    openFile->readLF(geomTransforms[object].m_rotation.w);

                    float x, y, z;
                    openFile->readLF(x);
                    openFile->readLF(y);
                    openFile->readLF(z);

                    uint8_t meshInd;
                    openFile->read8(meshInd);

                    geomTransforms[object].m_geometry = new physx::PxTriangleMeshGeometry(m_triangleMeshes[meshInd].getTriangleMesh(), 
                        physx::PxMeshScale(physx::PxVec3(x, y, z), physx::PxQuat::createIdentity()));

                    uint32_t selfGroups;
                    uint32_t collisionGroups;

                    openFile->readL32(selfGroups);
                    openFile->readL32(collisionGroups);

                    geomTransforms[object].m_collisionMask = createGroupsMask(selfGroups, collisionGroups);
                }
                break;

            case ShapeType::CONVEX_MESH:
                {
                    openFile->readLF(geomTransforms[object].m_offset.x);
                    openFile->readLF(geomTransforms[object].m_offset.y);
                    openFile->readLF(geomTransforms[object].m_offset.z);

                    openFile->readLF(geomTransforms[object].m_rotation.x);
                    openFile->readLF(geomTransforms[object].m_rotation.y);
                    openFile->readLF(geomTransforms[object].m_rotation.z);
                    openFile->readLF(geomTransforms[object].m_rotation.w);

                    float x, y, z;
                    openFile->readLF(x);
                    openFile->readLF(y);
                    openFile->readLF(z);

                    uint8_t meshInd;
                    openFile->read8(meshInd);

                    geomTransforms[object].m_geometry = new physx::PxConvexMeshGeometry(m_convexMeshes[meshInd].getConvexMesh(), 
                        physx::PxMeshScale(physx::PxVec3(x, y, z), physx::PxQuat::createIdentity()));

                    uint32_t selfGroups;
                    uint32_t collisionGroups;

                    openFile->readL32(selfGroups);
                    openFile->readL32(collisionGroups);

                    geomTransforms[object].m_collisionMask = createGroupsMask(selfGroups, collisionGroups);
                }
                break;
            }
        }
    }

    m_state = RES_LOADED;
}
}