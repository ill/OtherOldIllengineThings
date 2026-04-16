#ifndef ILL_RESOURCEMANAGER_H__
#define ILL_RESOURCEMANAGER_H__

#include "../Logging/logging.h"
#include <string>
#include <map>
#include <vector>

#include "LruCache.h"
#include "Pool.h"

/**
*/
template<typename T, typename Loader, typename LoadArgs = std::string>
class ResourceManager {
private:
    typedef LruCache<size_t, T> LruCacheType;

public:
    ResourceManager(Loader * loader)      
        : m_loader(loader),        

        m_resourceCache([this] (size_t id) {
            T * resource = new T();
            resource->load(*this->m_loadArgsArray[id], this->m_loader);

            return resource;
        })
    {}

    ~ResourceManager() {}

    inline Loader * getLoader() const {
        return m_loader;
    }

    inline void setLoader(Loader * loader) {
        m_loader = loader;
    }
    
    inline size_t getIdForLoadArgs(const LoadArgs& loadArgs) const {
        auto insertIter = m_loadArgsMap.emplace(loadArgs, m_loadArgsArray.size());

        if(insertIter.second) {
            m_loadArgsArray.emplace_back(&(insertIter.first->first)); 
        }

        return insertIter.first->second;
    }

    inline RefCountPtr<T> getResource(size_t resourceId) {
        return m_resourceCache.getElement(resourceId);
    }

    inline void setResourceEvictionSeconds(std::chrono::steady_clock::duration value) {
        m_resourceCache.m_evictionSeconds = value;
    }

    inline std::chrono::steady_clock::duration getResourceEvictionSeconds() const {
        return m_resourceCache.m_evictionSeconds;
    }

private:
    Loader * m_loader;
    LruCacheType m_resourceCache;
    mutable std::map<LoadArgs, size_t> m_loadArgsMap;   
    mutable std::vector<const LoadArgs *> m_loadArgsArray;
};

#endif
