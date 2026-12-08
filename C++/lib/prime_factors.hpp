#ifndef ALGORITHM_LIB_PRIME_FACTORS_HPP
#define ALGORITHM_LIB_PRIME_FACTORS_HPP 1

// ――――――――――――――――――――――――――――――――
//  prime factorization
// ――――――――――――――――――――――――――――――――
template <typename T>
unordered_map<T, int> prime_factors(T n) {
    unordered_map<T, int> res;
    for (T i = 2; i * i <= n; i++) {
        while (n % i == 0) {
            res[i]++;
            n /= i;
        }
    }
    if (n != 1) res[n] = 1;
    return res;
}

#endif  // ALGORITHM_LIB_PRIME_FACTORS_HPP
