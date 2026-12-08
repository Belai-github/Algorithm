// ――――――――――――――――――――――――――――――――
//  divisors
// ――――――――――――――――――――――――――――――――
template <typename T>
vector<T> divisors(T n) {
    vector<T> res;
    for (T i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            res.push_back(i);
            if (i * i != n) res.push_back(n / i);
        }
    }
    sort(res.begin(), res.end());
    return res;
}
