#ifndef ALGORITHM_LIB_SIEVE_OF_ERATOSTHENES_HPP
#define ALGORITHM_LIB_SIEVE_OF_ERATOSTHENES_HPP 1

// ――――――――――――――――――――――――――――――――
//  Sieve of Eratosthenes
// ――――――――――――――――――――――――――――――――
vector<bool> Sieve_of_Eratosthenes(int n = 1000000) {
    vector<bool> is_prime(n + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= n; i++) {
        if (is_prime[i]) {
            for (int j = i * i; j <= n; j += i)
                is_prime[j] = false;
        }
    }
    return is_prime;
}

#endif  // ALGORITHM_LIB_SIEVE_OF_ERATOSTHENES_HPP
