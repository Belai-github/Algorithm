#ifndef ALGORITHM_LIB_ARBITRARY_MOD_CONVOLUTION_HPP
#define ALGORITHM_LIB_ARBITRARY_MOD_CONVOLUTION_HPP 1

#include <atcoder/convolution>
#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

template <class T>
std::vector<T> arbitrary_convolution(const std::vector<T>& a, const std::vector<T>& b) {
    if (a.empty() || b.empty()) return {};

    constexpr std::size_t max_size = 1 << 23;
    assert(a.size() <= max_size && b.size() <= max_size - a.size() + 1);

    using mint1 = atcoder::static_modint<998244353>;
    using mint2 = atcoder::static_modint<754974721>;
    using mint3 = atcoder::static_modint<167772161>;

    auto convolve = [&](auto zero) {
        using mint = decltype(zero);
        std::vector<mint> left(a.size()), right(b.size());
        for (std::size_t i = 0; i < a.size(); ++i) left[i] = a[i].val();
        for (std::size_t i = 0; i < b.size(); ++i) right[i] = b[i].val();
        return atcoder::convolution(std::move(left), std::move(right));
    };

    const auto c1 = convolve(mint1(0));
    const auto c2 = convolve(mint2(0));
    const auto c3 = convolve(mint3(0));

    constexpr long long m1 = mint1::mod();
    constexpr long long m12 = m1 * mint2::mod();
    const auto inv_m1 = mint2(m1).inv();
    const auto inv_m12 = mint3(m12).inv();
    const T base1 = m1;
    const T base12 = m12;

    // 各係数を x1 + m1 * x2 + m12 * x3 の形で復元する。
    std::vector<T> result(c1.size());
    for (std::size_t i = 0; i < result.size(); ++i) {
        const long long x1 = c1[i].val();
        const long long x2 = ((c2[i] - mint2(x1)) * inv_m1).val();
        const long long x12 = x1 + m1 * x2;
        const int x3 = ((c3[i] - mint3(x12)) * inv_m12).val();
        result[i] = T(x1) + base1 * T(x2) + base12 * T(x3);
    }
    return result;
}

#endif  // ALGORITHM_LIB_ARBITRARY_MOD_CONVOLUTION_HPP
