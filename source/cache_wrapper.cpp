#include "cache_wrapper.h"

template<typename KeyType, typename ValueType>
cache_wrapper<KeyType, ValueType>::cache_wrapper(
        std::unique_ptr<i_cache<KeyType, ValueType>> cache_pointer_param,
        std::function<ValueType(KeyType)> compute_function_param,
        const std::string& function_name_param)
        : cache_pointer(std::move(cache_pointer_param)),
          compute_function(compute_function_param),
          function_name(function_name_param) {}

template<typename KeyType, typename ValueType>
ValueType cache_wrapper<KeyType, ValueType>::compute(const KeyType& key) {
    try {
        return cache_pointer->get(key);
    } catch (const cache_key_not_found_exception&) {
        ValueType result = compute_function(key);
        cache_pointer->put(key, result);
        return result;
    }
}

template<typename KeyType, typename ValueType>
size_t cache_wrapper<KeyType, ValueType>::cache_size() const {
    return cache_pointer->size();
}

template<typename KeyType, typename ValueType>
size_t cache_wrapper<KeyType, ValueType>::cache_capacity() const {
    return cache_pointer->capacity();
}

template<typename KeyType, typename ValueType>
void cache_wrapper<KeyType, ValueType>::clear_cache() {
    cache_pointer->clear();
}

template class cache_wrapper<int, long long>;