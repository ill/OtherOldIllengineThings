#ifndef ILL_MESH_H__
#define ILL_MESH_H__

#include <string>
#include "../../../Util/ResourceBase.h"
#include "../../../Util/ResourceManager.h"
#include "../../../Math/MeshData.h"

namespace illGraphics {

class GraphicsBackend;

/**
Contains some mesh and its associated vertex buffer objects and index buffer objects.
*/
class Mesh : public ResourceBase<GraphicsBackend> {
public:
    /**
    Specifies how the mesh data will be used on the graphics backend.
    MODIFY_ONCE_USE_MANY will be used most often.
    This helps the backend graphics API allocate the mesh data in the best memory location for better performance.
    */
    enum class Usage {
        /**
        Data is modified once and used a few times.
        Use this for throwaway draw buffers, usually used for debug drawing some object for a frame.
        Sometimes it may be better to use MODIFY_MANY_USE_MANY if drawing lots of debugging every frame.
        */
        MODIFY_ONCE_USE_FEW,

        /**
        Data is modified once and used many times.
        This is used for meshes that are loaded in from disk and drawn, for example.
        */
        MODIFY_ONCE_USE_MANY,

        /**
        Data is modified many times and used many times.
        This may be good for debug drawing every frame or for dynamically changing geometry modified on the CPU.
        */
        MODIFY_MANY_USE_MANY
    };

    Mesh()
        : m_meshFrontendData(NULL),
        m_meshBackendData(NULL)
    {}

    ~Mesh() {
        unload();
    }
        
    virtual void unload();
    virtual void reload(GraphicsBackend * backend);

    /**
    If not loading a resource managed mesh from a file, use this.
    */
    void setFrontendDataInternal(MeshData<> * mesh);

    /**
    If not loading a resource managed mesh from a file, first call setFrontentDataInternal.
    Then transfer the front end data to the backend so it can reside in the graphics backend API memory.
    @param loader The graphics backend.
    @param vertexBufferUsage How will this vertex buffer object mesh data be used.  @see Usage.
    @param indexBufferUsage How will this index buffer object mesh data be used.  @see Usage.
    @param freeFrontendData Whether or not to free the frontend data afterwards.  This is good if the data is modified once.
        If the data is modified many times, it's best to not free the front end data and to just keep modifying it after calling setFrontentDataInternal() once.
    */
    void frontendBackendTransferInternal(GraphicsBackend * loader, Usage vertexBufferUsage = Usage::MODIFY_ONCE_USE_MANY, Usage indexBufferUsage = Usage::MODIFY_ONCE_USE_MANY, bool freeFrontendData = true);

    inline void * getMeshBackendData() const {
        return m_meshBackendData;
    }

    inline MeshData<> * getMeshFrontentData() const {
        return m_meshFrontendData;
    }

private:
    MeshData<> * m_meshFrontendData;
    void * m_meshBackendData;
};

typedef ResourceManager<Mesh, GraphicsBackend> MeshManager;
}

#endif
