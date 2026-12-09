#ifndef ALGORITHM_LIB_TESTS_COMMON_HPP
#define ALGORITHM_LIB_TESTS_COMMON_HPP
#include <bits/stdc++.h>

namespace test {
inline constexpr unsigned seed = 20261209;
inline std::mt19937 rng(seed);
inline std::string context;
inline int integer(int lo, int hi) {
    return std::uniform_int_distribution<int>(lo, hi)(rng);
}
inline void check(bool ok, const char* expr, const char* file, int line) {
    if (ok) return;
    std::cerr << file << ':' << line << ": " << expr
              << "\nseed=" << seed << " context=" << context << '\n';
    std::abort();
}
}
#define CHECK(...) ::test::check(static_cast<bool>((__VA_ARGS__)), #__VA_ARGS__, __FILE__, __LINE__)
#endif
