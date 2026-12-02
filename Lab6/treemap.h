#ifndef _TREEMAP_H_
#define _TREEMAP_H_

#include <cstdlib>

template <class K, class V>
struct treemap_t    {
    struct pair_t   {
        K key;
        V value;
    };
};

#endif