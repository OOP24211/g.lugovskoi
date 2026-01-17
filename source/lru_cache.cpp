#include "lru_cache.h"
#include <stdexcept>

template<typename KeyType, typename ValueType>
lru_cache<KeyType, ValueType>::lru_cache(size_t capacity) : capacity_value(capacity) {
    if (capacity == 0) {
        throw std::invalid_argument("the capacity must be greater than 0");
    }
}

template<typename KeyType, typename ValueType>
ValueType lru_cache<KeyType, ValueType>::get(const KeyType& key) {
    auto it = node_map.find(key);
    if (it == node_map.end()) {
        throw cache_key_not_found_exception("key not found in cache");
    }
    node_list.splice(node_list.begin(), node_list, it->second);
    return it->second->second;
}

template<typename KeyType, typename ValueType>
void lru_cache<KeyType, ValueType>::put(const KeyType& key, const ValueType& value) {
    auto it = node_map.find(key);
    if (it != node_map.end()) {
        it->second->second = value;
        node_list.splice(node_list.begin(), node_list, it->second);
        return;
    }

    if (node_list.size() >= capacity_value) {
        auto last = node_list.end();
        last--;
        node_map.erase(last->first);
        node_list.pop_back();
    }

    node_list.emplace_front(key, value);
    node_map[key] = node_list.begin();
}

template<typename KeyType, typename ValueType>
ValueType& lru_cache<KeyType, ValueType>::operator[](const KeyType& key) {
    auto it = node_map.find(key);
    if (it != node_map.end()) {
        node_list.splice(node_list.begin(), node_list, it->second);
        return it->second->second;
    }

    if (node_list.size() >= capacity_value) {
        auto last = node_list.end();
        last--;
        node_map.erase(last->first);
        node_list.pop_back();
    }

    node_list.emplace_front(key, ValueType{});
    node_map[key] = node_list.begin();
    return node_list.front().second;
}

template<typename KeyType, typename ValueType>
bool lru_cache<KeyType, ValueType>::contains(const KeyType& key) const {
    return node_map.find(key) != node_map.end();
}

template<typename KeyType, typename ValueType>
size_t lru_cache<KeyType, ValueType>::size() const {
    return node_list.size();
}

template<typename KeyType, typename ValueType>
size_t lru_cache<KeyType, ValueType>::capacity() const {
    return capacity_value;
}

template<typename KeyType, typename ValueType>
void lru_cache<KeyType, ValueType>::clear() {
    node_map.clear();
    node_list.clear();
}

template class lru_cache<int, long long>;
template class lru_cache<int, int>;