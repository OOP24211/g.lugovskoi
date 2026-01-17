#ifndef i_cache_h
#define i_cache_h

#include <stdexcept>
#include <string>

class cache_key_not_found_exception : public std::runtime_error {
public:
    explicit cache_key_not_found_exception(const std::string& message)
            : std::runtime_error(message) {}
};

template<typename KeyType, typename ValueType>
class i_cache {
public:
    virtual ~i_cache() = default;

    virtual ValueType get(const KeyType& key) = 0;
    virtual void put(const KeyType& key, const ValueType& value) = 0;
    virtual ValueType& operator[](const KeyType& key) = 0;
    virtual bool contains(const KeyType& key) const = 0;
    virtual size_t size() const = 0;
    virtual size_t capacity() const = 0;
    virtual void clear() = 0;
};

#endif