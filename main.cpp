#include <iostream>
#include <memory>
#include "lru_cache.h"
#include "lfu_cache.h"
#include "cache_wrapper.h"
#include "fibonacci_calculator.h"

enum class cache_type { lru, lfu };

template<typename KeyType, typename ValueType>
std::unique_ptr<cache_wrapper<KeyType, ValueType>> create_cache_wrapper(
        cache_type type,
size_t capacity,
        std::function<ValueType(KeyType)> compute_function,
const std::string& function_name) {

std::unique_ptr<i_cache<KeyType, ValueType>> cache_pointer;

switch (type) {
case cache_type::lru:
cache_pointer = std::make_unique<lru_cache<KeyType, ValueType>>(capacity);
break;
case cache_type::lfu:
cache_pointer = std::make_unique<lfu_cache<KeyType, ValueType>>(capacity);
break;
}

return std::make_unique<cache_wrapper<KeyType, ValueType>>(
std::move(cache_pointer), compute_function, function_name);
}

int main() {
    const size_t default_capacity = 10;

    std::cout << "1:LRU 2:LFU: ";
    int cache_choice;
    std::cin >> cache_choice;

    cache_type current_type = (cache_choice == 2) ? cache_type::lfu : cache_type::lru;

    auto wrapper = create_cache_wrapper<int, long long>(
            current_type,
            default_capacity,
            [](int number) { return fibonacci_calculator::calculate(number); },
            "fibonacci"
    );

    int number;
    while (true) {
        std::cin >> number;

        if (number < 0) break;

        try {
            long long result = wrapper->compute(number);
            std::cout << result << std::endl;
        } catch (const std::exception& exception) {
            std::cout << exception.what() << std::endl;
        }
    }

    return 0;
}