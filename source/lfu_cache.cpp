#include "lfu_cache.h"
#include <stdexcept>

template<typename KeyType, typename ValueType>
lfu_cache<KeyType, ValueType>::lfu_cache(size_t capacity)
        : capacity_value(capacity), minimum_frequency(0) {
    if (capacity == 0) {
        throw std::invalid_argument("the capacity must be greater than 0");
    }
}

template<typename KeyType, typename ValueType>
ValueType lfu_cache<KeyType, ValueType>::get(const KeyType& key) {
    auto it = key_map.find(key);
    if (it == key_map.end()) {
        throw cache_key_not_found_exception("key not found in cache");
    }

    ValueType value = it->second.first;
    int freq = it->second.second;

    frequency_map[freq].erase(key_iter_map[key]);
    if (frequency_map[freq].empty()) {
        frequency_map.erase(freq);
        if (minimum_frequency == freq) {
            minimum_frequency++;
        }
    }

    frequency_map[freq + 1].push_back(key);
    key_iter_map[key] = --frequency_map[freq + 1].end();
    key_map[key].second = freq + 1;

    return value;
}

template<typename KeyType, typename ValueType>
void lfu_cache<KeyType, ValueType>::put(const KeyType& key, const ValueType& value) {
    if (capacity_value == 0) return;

    auto it = key_map.find(key);
    if (it != key_map.end()) {
        it->second.first = value;
        get(key);
        return;
    }

    if (key_map.size() >= capacity_value) {
        auto& min_freq_list = frequency_map[minimum_frequency];
        KeyType key_to_remove = min_freq_list.front();
        min_freq_list.pop_front();
        key_map.erase(key_to_remove);
        key_iter_map.erase(key_to_remove);

        if (min_freq_list.empty()) {
            frequency_map.erase(minimum_frequency);
        }
    }

    key_map[key] = {value, 1};
    frequency_map[1].push_back(key);
    key_iter_map[key] = --frequency_map[1].end();
    minimum_frequency = 1;
}

template<typename KeyType, typename ValueType>
ValueType& lfu_cache<KeyType, ValueType>::operator[](const KeyType& key) {
    auto it = key_map.find(key);
    if (it != key_map.end()) {
        get(key);
        return it->second.first;
    }

    if (key_map.size() >= capacity_value) {
        auto& min_freq_list = frequency_map[minimum_frequency];
        KeyType key_to_remove = min_freq_list.front();
        min_freq_list.pop_front();
        key_map.erase(key_to_remove);
        key_iter_map.erase(key_to_remove);

        if (min_freq_list.empty()) {
            frequency_map.erase(minimum_frequency);
        }
    }

    key_map[key] = {ValueType{}, 1};
    frequency_map[1].push_back(key);
    key_iter_map[key] = --frequency_map[1].end();
    minimum_frequency = 1;
    return key_map[key].first;
}

template<typename KeyType, typename ValueType>
bool lfu_cache<KeyType, ValueType>::contains(const KeyType& key) const {
    return key_map.find(key) != key_map.end();
}

template<typename KeyType, typename ValueType>
size_t lfu_cache<KeyType, ValueType>::size() const {
    return key_map.size();
}

template<typename KeyType, typename ValueType>
size_t lfu_cache<KeyType, ValueType>::capacity() const {
    return capacity_value;
}

template<typename KeyType, typename ValueType>
void lfu_cache<KeyType, ValueType>::clear() {
    key_map.clear();
    frequency_map.clear();
    key_iter_map.clear();
    minimum_frequency = 0;
}

template class lfu_cache<int, long long>;
template class lfu_cache<int, int>;