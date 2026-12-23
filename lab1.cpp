#include <cstdint>
#include <iostream>
using u64 = std::uint64_t;

u64 addmod(u64 a, u64 b, u64 p) {
    return a >= p - b ? a - (p - b) : a + b;
}

u64 mulmod(u64 a, u64 b, u64 p) {
    u64 r = 0;
    a %= p;
    while (b) {
        if (b & 1) r = addmod(r, a, p);
        a = addmod(a, a, p);
        b >>= 1;
    }
    return r;
}

u64 powmod(u64 a, u64 e, u64 p) {
    u64 r = 1 % p;
    a %= p;
    while (e) {
        if (e & 1) r = mulmod(r, a, p);
        a = mulmod(a, a, p);
        e >>= 1;
    }
    return r;
}

bool isPrime(u64 n) {
    const u64 bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    if (n < 2) return false;
    for (u64 q : bases)
        if (n % q == 0) return n == q;
    u64 d = n - 1;
    int s = 0;
    while (!(d & 1)) { d >>= 1; ++s; }
    for (u64 a : bases) {
        u64 x = powmod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int i = 1; i < s && composite; ++i) {
            x = mulmod(x, x, n);
            if (x == n - 1) composite = false;
        }
        if (composite) return false;
    }
    return true;
}

int main() {
    u64 p, a, b, e;
    std::cout << "Простое p: ";
    if (!(std::cin >> p) || !isPrime(p)) {
        std::cout << "p должно быть простым\n";
        return 1;
    }
    std::cout << "a b (неотрицательные): ";
    if (!(std::cin >> a >> b)) return 1;
    std::cout << "a * b mod p = " << mulmod(a, b, p) << '\n';
    std::cout << "Показатель e: ";
    if (!(std::cin >> e)) return 1;
    std::cout << "a ^ e mod p = " << powmod(a, e, p) << '\n';
}
