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
