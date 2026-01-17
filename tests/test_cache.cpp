#include <gtest/gtest.h>
#include "lru_cache.h"
#include "lfu_cache.h"
#include "cache_wrapper.h"
#include "fibonacci_calculator.h"

TEST(CacheTest, LRUCacheSimpleTest) {
lru_cache<int, long long> cache(3);

cache.put(1, 100);
cache.put(2, 200);
cache.put(3, 300);

EXPECT_EQ(cache.get(1), 100);

cache.put(4, 400);

EXPECT_THROW(cache.get(2), cache_key_not_found_exception);
EXPECT_EQ(cache.get(3), 300);
EXPECT_EQ(cache.get(4), 400);
}

TEST(CacheTest, LRUCacheHardTest) {
lru_cache<int, long long> cache(3);

cache.put(1, 100);
cache.put(2, 200);
cache.put(3, 300);

EXPECT_EQ(cache.get(1), 100);

cache.get(1);
cache.get(1);
cache.get(1);
cache.get(2);
cache.get(3);

cache.put(4, 400);

EXPECT_THROW(cache.get(1), cache_key_not_found_exception);
EXPECT_EQ(cache.get(2), 200);
EXPECT_EQ(cache.get(3), 300);
EXPECT_EQ(cache.get(4), 400);
}

TEST(CacheTest, LFUCacheSimpleTest) {
lfu_cache<int, long long> cache(3);

cache.put(1, 100);
cache.put(2, 200);
cache.put(3, 300);

EXPECT_EQ(cache.get(1), 100);
EXPECT_EQ(cache.get(3), 300);

cache.get(1);
cache.get(3);

cache.put(4, 400);

EXPECT_THROW(cache.get(2), cache_key_not_found_exception);
EXPECT_EQ(cache.get(3), 300);
EXPECT_EQ(cache.get(4), 400);
}

TEST(CacheTest, LFUCacheHardTest) {
lfu_cache<int, long long> cache(3);

cache.put(1, 100);
cache.put(2, 200);
cache.put(3, 300);

EXPECT_EQ(cache.get(1), 100);

cache.get(1);

cache.get(2);
cache.get(2);

cache.get(3);

cache.put(4, 400);

EXPECT_THROW(cache.get(3), cache_key_not_found_exception);
EXPECT_EQ(cache.get(1), 100);
EXPECT_EQ(cache.get(2), 200);
EXPECT_EQ(cache.get(4), 400);
}

TEST(CacheTest, CacheWrapperFibonacciTest) {
auto cache = std::make_unique<lru_cache<int, long long>>(3);
auto wrapper = std::make_unique<cache_wrapper<int, long long>>(
std::move(cache),
[](int n) { return fibonacci_calculator::calculate(n); },
"fibonacci"
);

EXPECT_EQ(wrapper->compute(5), 5);
EXPECT_EQ(wrapper->compute(5), 5);
EXPECT_EQ(wrapper->cache_size(), 1);

EXPECT_EQ(wrapper->compute(6), 8);
EXPECT_EQ(wrapper->cache_size(), 2);

EXPECT_EQ(wrapper->compute(7), 13);
EXPECT_EQ(wrapper->cache_size(), 3);

EXPECT_EQ(wrapper->compute(8), 21);
EXPECT_EQ(wrapper->cache_size(), 3);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}