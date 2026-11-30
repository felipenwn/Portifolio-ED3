#include <cassert>
#include <iostream>
#include <vector>

// Uma passagem: Theta(n) tempo e Theta(1) espaço adicional.
long long soma(const std::vector<int>& v) {
    long long total = 0;
    for (int x : v) total += x;
    return total;
}

int main() {
    std::vector<int> v{1, 2, 3, 4, 5};
    std::cout << "Soma percorrendo o vetor: " << soma(v) << '\n';
    // A fórmula só vale para 1 + 2 + ... + n, não para qualquer vetor.
    long long n = 5;
    std::cout << "Formula para 1 ate 5: " << n * (n + 1) / 2 << '\n';
    assert(soma(v) == 15);
    assert(soma({}) == 0);
    assert(soma({-5, 2, 8}) == 5);
}
