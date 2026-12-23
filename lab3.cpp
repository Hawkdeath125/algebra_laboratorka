#include <cmath>
#include <cstdint>
#include <iostream>
#include <unordered_map>
using u64 = std::uint64_t;

template <class Mul>
long long bsgs(u64 a, u64 b, u64 order, Mul mul) {
    if (b == 1) return 0;
    u64 m = static_cast<u64>(std::ceil(std::sqrt(static_cast<double>(order))));
    if (m == 0) m = 1;

    std::unordered_map<u64, u64> baby;
    u64 cur = b, am = 1;
    for (u64 j = 0; j < m; ++j) {
        baby[cur] = j;
        cur = mul(cur, a);
        am = mul(am, a);
    }
    u64 giant = 1;
    for (u64 i = 1; i <= m; ++i) {
        giant = mul(giant, am);
        auto it = baby.find(giant);
        if (it != baby.end()) return static_cast<long long>(i * m - it->second);
    }
    return -1;
}

u64 gfMul(u64 a, u64 b) {
    u64 r = 0;
    while (b) {
        if (b & 1) r ^= a;
        a <<= 1;
        if (a & 0x100) a ^= 0x11B;
        b >>= 1;
    }
    return r;
}

bool isPrime(u64 n) {
    if (n < 2) return false;
    for (u64 d = 2; d * d <= n; ++d)
        if (n % d == 0) return false;
    return true;
}

void print(long long x) {
    if (x < 0) std::cout << "Решения нет\n";
    else std::cout << "x = " << x << '\n';
}

int main() {
    int mode;
    u64 a, b;
    std::cout << "1 - GF(p), 2 - GF(256): ";
    if (!(std::cin >> mode)) return 1;

    if (mode == 1) {
        u64 p;
        std::cout << "p a b (десятичные, p <= 10^12): ";
        if (!(std::cin >> p >> a >> b) || p > 1000000000000ULL || !isPrime(p)) {
            std::cout << "Неверный ввод: p должно быть простым <= 10^12\n";
            return 1;
        }
        a %= p;
        b %= p;
        if (a == 0 || b == 0) {
            std::cout << "a и b не должны делиться на p\n";
            return 1;
        }
        print(bsgs(a, b, p - 1, [p](u64 x, u64 y) {
            return static_cast<u64>(static_cast<unsigned __int128>(x) * y % p);
        }));
    } else if (mode == 2) {
        std::cout << "a b в hex (01..ff): ";
        if (!(std::cin >> std::hex >> a >> b) || !a || !b || a > 255 || b > 255) {
            std::cout << "Неверный ввод\n";
            return 1;
        }
        print(bsgs(a, b, 255, gfMul));
    } else {
        std::cout << "Неизвестный режим\n";
        return 1;
    }
}
