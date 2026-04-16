#ifndef ILL_RANDOM_BUCKETS_H_
#define ILL_RANDOM_BUCKETS_H_

#include <cassert>
#include <glm/glm.hpp>
#include <vector>

/**
Used to help choose from some buckets with a random roll when the different different buckets have different probabilities of being chosen.
*/
template<typename T = glm::mediump_float, typename R = int>
class RandomBuckets {
public:    
    struct BucketInfo {
        BucketInfo(const T& probability, const R& result)
            : m_probabilityBoundary(probability),
            m_result(result)
        {}

        T m_probabilityBoundary;
        R m_result;
    };

    /**
    Call this first for all the buckets that need to be set up, then call normalizeBuckets.

    @param probability The relative probability of this bucket compared to other buckets.
        This should be any number greater than zero.
        If one bucket is added with a probability of 10 and another with a probability of 900, that'll later
        normalize out to .01 and .99.
    @param result The result that would be returned for this bucket
    */
    inline void preAddResult(const T& probability, const R& result) {
        m_buckets.emplace_back(probability, result);
    }

    /**
    Call this after all preAddResult calls are done to normalize the buckets.
    You shouldn't call preAddResult any more after this, but you can call removeResult.
    */
    void normalizeBuckets() {
        //get the total of the probabilities
        T total = (T)0;

        for(size_t bucket = 0; bucket < m_buckets.size(); bucket++) {
            total += m_buckets[bucket].m_probabilityBoundary;            
        }

        //now normalize them and also set them to a value relative to the last bucket
        T rollingTotal = (T)0;

        for(size_t bucket = 0; bucket < m_buckets.size(); bucket++) {
            rollingTotal += (m_buckets[bucket].m_probabilityBoundary / total);
            m_buckets[bucket].m_probabilityBoundary = rollingTotal;            
        }
    }

    /**
    Removes a result and its bucket.
    This automatically recalculates the probabilities of other buckets being chosen
    to account for this bucket being removed based on the removed bucket's probability.

    If the result isn't in the buckets, nothing happens.
    */
    void removeResult(const R& result) {
        if(m_buckets.empty()) {
            return;
        }

        //find result
        auto iter = m_buckets.begin();

        {
            bool found = false;
            for(; iter != m_buckets.end(); iter++) {
                if(iter->m_result == result) {
                    found = true;
                    break;
                }
            }

            if(!found) {
                return;
            }
        }

        //find distance between this bucket and one before
        T bucketDistance = m_buckets.m_probabilityBoundary;

        if(iter != m_buckets.begin()) {
            bucketDistance -= (iter - 1)->m_probabilityBoundary;
        }
        
        m_buckets.erase(iter);

        bucketDistance /= (T)m_buckets.size();

        //increment bucket boundaries
        for(size_t bucket = 1; bucket <= m_buckets.size(); bucket++) {
            m_buckets[bucket].m_probabilityBoundary += bucketDistance * bucket;
        }
    }

    /**
    Returns the result for a rolled probability.
    The probability value needs to be between 0.0 and 1.0.

    Returns -1 if there are no random buckets to choose from.

    @param Some value between 0.0 and 1.0 provided by your favorite random number generator.
    */
    R getResult(T probability) const {
        assert(probability >= (T)0 && probability <= (T)1);

        if(m_buckets.empty()) {
            return (R)-1;
        }

        size_t res = 0;

        for(; res < m_buckets.size(); res++) {
            if(m_buckets[res].m_probabilityBoundary <= probability) {
                return res;
            }
        }
    }

    inline void clear() {
        m_buckets.clear();
    }

    inline const std::vector<BucketInfo>& getBuckets() const {
        return m_buckets;
    }

    inline T getBucketProbability(size_t element) const {
        return m_buckets.empty() 
            ? (T)0
            : element == 0 
                ? m_buckets[element].m_probabilityBoundary
                : m_buckets[element].m_probabilityBoundary - m_buckets[element - 1].m_probabilityBoundary;
    }

private:
    std::vector<BucketInfo> m_buckets;
};

#endif