#ifndef lfu_cache_h
#define lfu_cache_h

#include "i_cache.h"
#include <list>
#include <unordered_map>

template<typename KeyType, typename ValueType>
class lfu_cache : public i_cache<KeyType, ValueType> {
public:
    explicit lfu_cache(size_t capacity);
    ~lfu_cache() override = default;

    ValueType get(const KeyType& key) override;
    void put(const KeyType& key, const ValueType& value) override;
    ValueType& operator[](const KeyType& key) override;
    bool contains(const KeyType& key) const override;
    size_t size() const override;
    size_t capacity() const override;
    void clear() override;

private:
    size_t capacity_value;
    size_t minimum_frequency;
    std::unordered_map<KeyType, std::pair<ValueType, int>> key_map;
    std::unordered_map<int, std::list<KeyType>> frequency_map;
    std::unordered_map<KeyType, typename std::list<KeyType>::iterator> key_iter_map;
};

#endif