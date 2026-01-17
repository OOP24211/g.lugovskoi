#ifndef lru_cache_h
#define lru_cache_h

#include "i_cache.h"
#include <list>
#include <unordered_map>

template<typename KeyType, typename ValueType>
class lru_cache : public i_cache<KeyType, ValueType> {
public:
    explicit lru_cache(size_t capacity);
    ~lru_cache() override = default;

    ValueType get(const KeyType& key) override;
    void put(const KeyType& key, const ValueType& value) override;
    ValueType& operator[](const KeyType& key) override;
    bool contains(const KeyType& key) const override;
    size_t size() const override;
    size_t capacity() const override;
    void clear() override;

private:
    size_t capacity_value;
    std::list<std::pair<KeyType, ValueType>> node_list;
    std::unordered_map<KeyType, typename std::list<std::pair<KeyType, ValueType>>::iterator> node_map;
};

#endif