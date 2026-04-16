#include "tests.h"
#include "../Util/LruCache.h"
#include <chrono>
#include <thread>

void testLruCache() {
    std::function<int* (size_t)> createFunc = 
        [] (size_t src) {
            int * res = new int();
            *res = src + 1;

            return res;
        };

    {
        LruCache<size_t, int> cache(createFunc, 0, std::chrono::seconds(2));

        cache.getElement(0);
        cache.getElement(1);
        cache.getElement(2);
        cache.getElement(3);

        std::this_thread::sleep_for(std::chrono::seconds(2));

        cache.getElement(4);
        cache.getElement(0);
        cache.getElement(1);
        cache.getElement(2);
        cache.getElement(3);
    }
}