#ifndef cache_wrapper_h
#define cache_wrapper_h

#include "i_cache.h"
#include <memory>
#include <functional>
#include <string>

template<typename KeyType, typename ValueType>
class cache_wrapper {
public:
    cache_wrapper(std::unique_ptr<i_cache<KeyType, ValueType>> cache_pointer_param,
    std::function<ValueType(KeyType)> compute_function_param,
    const std::string& function_name_param);

    ValueType compute(const KeyType& key);
    size_t cache_size() const;
    size_t cache_capacity() const;
    void clear_cache();

private:
    std::unique_ptr<i_cache<KeyType, ValueType>> cache_pointer;
    std::function<ValueType(KeyType)> compute_function;
    std::string function_name;
};

#endif