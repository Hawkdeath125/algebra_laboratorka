#include <cstdint>
#include <iostream>
#include <stdexcept>
using u8 = std::uint8_t;

u8 add(u8 a, u8 b) { return a ^ b; }

u8 neg(u8 a) { return a; }

u8 mul(u8 a, u8 b) {
    u8 r = 0;
    while (b) {
        if (b & 1) r ^= a;
        bool carry = a & 0x80;
        a <<= 1;
        if (carry) a ^= 0x1B;
        b >>= 1;
    }
    return r;
}

u8 power(u8 a, unsigned e) {
    u8 r = 1;
    while (e) {
        if (e & 1) r = mul(r, a);
        a = mul(a, a);
        e >>= 1;
    }
    return r;
}

u8 inverse(u8 a) {
    if (a == 0) throw std::invalid_argument("у нуля нет обратного");
    return power(a, 254);
}

int main() {
    for (int i = 0; i < 256; ++i) {
        u8 x = static_cast<u8>(i);
        if (add(x, neg(x)) != 0 || (x && mul(x, inverse(x)) != 1)) {
            std::cout << "Ошибка на элементе " << i << '\n';
            return 1;
        }
    }
    unsigned a, b;
    std::cout << "Два элемента в hex (00..ff): ";
    if (!(std::cin >> std::hex >> a >> b) || a > 255 || b > 255) {
        std::cout << "Неверный ввод\n";
        return 1;
    }
    std::cout << std::hex;
    std::cout << "a + b = " << +add(a, b) << '\n';
    std::cout << "a * b = " << +mul(a, b) << '\n';
    for (u8 x : {u8(a), u8(b)}) {
        std::cout << "-" << +x << " = " << +neg(x) << '\n';
        if (x) std::cout << +x << "^(-1) = " << +inverse(x) << '\n';
        else std::cout << "у 0 нет обратного по умножению\n";
    }
}
