#ifndef ALGORITHM_LIB_SMALLESTPRIMEFACTOR_HPP
#define ALGORITHM_LIB_SMALLESTPRIMEFACTOR_HPP 1

// ――――――――――――――――――――――――――――――――
//  Smallest Prime Factor
// ――――――――――――――――――――――――――――――――
vector<long long> spf;
void spf_init(long long n = 10000000) {
    spf.resize(n + 1);
    iota(spf.begin(), spf.end(), 0LL);
    spf[0] = spf[1] = -1;
    for (int i = 2; i * i <= n; i++)
        if (spf[i] == i)
            for (int j = i * i; j <= n; j += i)
                if (spf[j] == j)
                    spf[j] = i;
}

unordered_map<long long, int> prime_factors(long long n) {
    assert(1 <= n && n < spf.size());
    unordered_map<long long, int> res;
    if (n == 1) return res;
    while (n > 1) {
        ll p = spf[n];
        res[p]++;
        n /= p;
    }
    return res;
}

#endif  // ALGORITHM_LIB_SMALLESTPRIMEFACTOR_HPP
