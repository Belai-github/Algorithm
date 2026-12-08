#ifndef ALGORITHM_LIB_FACTORIAL_HPP
#define ALGORITHM_LIB_FACTORIAL_HPP 1

// ――――――――――――――――――――――――――――――――
//  factorial
// ――――――――――――――――――――――――――――――――
vector<mint> fact, invf;
void fact_init(int m = 1000000) {
    fact.resize(m + 1);
    invf.resize(m + 1);
    fact[0] = 1;
    for (int i = 0; i < m; i++) fact[i + 1] = fact[i] * (i + 1);
    invf[m] = fact[m].inv();
    for (int i = m - 1; i >= 0; i--) invf[i] = invf[i + 1] * (i + 1);
}

mint comb(long long n, long long r) {
    if (r < 0 || n < r) return 0;
    assert(n < (int)fact.size() && r < (int)invf.size());
    return fact[n] * invf[r] * invf[n - r];
}

#endif  // ALGORITHM_LIB_FACTORIAL_HPP
