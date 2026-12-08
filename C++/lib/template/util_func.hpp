#ifndef ALGORITHM_LIB_TEMPLATE_UTIL_FUNC_HPP
#define ALGORITHM_LIB_TEMPLATE_UTIL_FUNC_HPP 1

// ――――――――――――――――――――――――――――――――
//  yn
// ――――――――――――――――――――――――――――――――
bool yn(const bool b) {
    if (b) {
        cout << "Yes" << el;
    } else {
        cout << "No" << el;
    }
    return b;
}

// ――――――――――――――――――――――――――――――――
//  chmax, chmin
// ――――――――――――――――――――――――――――――――
template <class T>
bool chmax(T& a, const T& b) {
    if (a < b) {
        a = b;
        return true;
    }
    return false;
}

template <class T>
bool chmin(T& a, const T& b) {
    if (a > b) {
        a = b;
        return true;
    }
    return false;
}

// ――――――――――――――――――――――――――――――――
//  bit
// ――――――――――――――――――――――――――――――――
template <std::integral T>
constexpr int popcnt(const T x) noexcept {
    using U = std::make_unsigned_t<std::remove_cv_t<T>>;
    return std::popcount(static_cast<U>(x));
}

template <std::integral T>
constexpr int bitwid(const T x) noexcept {
    using U = std::make_unsigned_t<std::remove_cv_t<T>>;
    return std::bit_width(static_cast<U>(x));
}

template <std::integral T>
constexpr int ctz(const T x) noexcept {
    using U = std::make_unsigned_t<std::remove_cv_t<T>>;
    return std::countr_zero(static_cast<U>(x));
}

// ――――――――――――――――――――――――――――――――
//  scanl
// ――――――――――――――――――――――――――――――――
template <class T, class Op>
struct scan_identity;

template <class T, class U>
struct scan_identity<T, std::plus<U>> {
    static T value() {
        return T(0);
    }
};

template <class T, class U>
struct scan_identity<T, std::multiplies<U>> {
    static T value() {
        return T(1);
    }
};

template <class T, class U>
struct scan_identity<T, std::bit_and<U>> {
    static T value() {
        if constexpr (std::same_as<T, bool>) {
            return true;
        } else {
            return T(~T(0));
        }
    }
};

template <class T, class U>
struct scan_identity<T, std::bit_or<U>> {
    static T value() {
        return T(0);
    }
};

template <class T, class U>
struct scan_identity<T, std::bit_xor<U>> {
    static T value() {
        return T(0);
    }
};

template <class U>
struct scan_identity<bool, std::logical_and<U>> {
    static bool value() {
        return true;
    }
};

template <class U>
struct scan_identity<bool, std::logical_or<U>> {
    static bool value() {
        return false;
    }
};

template <class T, class Op = std::plus<>>
std::vector<T> scanl(
    const std::vector<T>& a,
    Op op = {},
    T e = scan_identity<T, Op>::value()) {
    std::vector<T> s;
    s.reserve(a.size() + 1);
    s.push_back(e);
    for (const T& x : a) {
        s.push_back(op(s.back(), x));
    }
    return s;
}

#endif  // ALGORITHM_LIB_TEMPLATE_UTIL_FUNC_HPP
