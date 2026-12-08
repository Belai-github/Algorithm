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
