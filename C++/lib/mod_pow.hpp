#ifndef ALGORITHM_LIB_MOD_POW_HPP
#define ALGORITHM_LIB_MOD_POW_HPP 1

// ――――――――――――――――――――――――――――――――
//  mod_pow
// ――――――――――――――――――――――――――――――――
long long mod_pow(long long a, long long n, const long long& mod = (long long)MOD) {
    __int128_t res = 1;
    __int128_t tmp = a % mod;
    (tmp += mod) %= mod;
    while (n > 0) {
        if (n & 1) (res *= tmp) %= mod;
        (tmp *= tmp) %= mod;
        n >>= 1;
    }
    return (long long)res;
}

#endif  // ALGORITHM_LIB_MOD_POW_HPP
