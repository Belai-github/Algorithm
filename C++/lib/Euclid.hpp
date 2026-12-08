#ifndef ALGORITHM_LIB_EUCLID_HPP
#define ALGORITHM_LIB_EUCLID_HPP 1

// ――――――――――――――――――――――――――――――――
//  gcd, lcm
// ――――――――――――――――――――――――――――――――
template <typename T>
T gcd(T a, T b) {
    return b ? gcd(b, a % b) : a;
}

template <typename T>
T lcm(T a, T b) {
    return a / gcd(a, b) * b;
}

#endif  // ALGORITHM_LIB_EUCLID_HPP
