#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

int particionar(std::vector<int>& v, int inicio, int fim) {
    int pivo = v[fim], limite = inicio;
    for (int j = inicio; j < fim; ++j) {
        if (v[j] <= pivo) {
            std::swap(v[limite], v[j]);
            ++limite;
        }
    }
    std::swap(v[limite], v[fim]);
    return limite;
}

void quickSort(std::vector<int>& v, int inicio, int fim) {
    if (inicio >= fim) return;
    int p = particionar(v, inicio, fim);
    quickSort(v, inicio, p - 1);
    quickSort(v, p + 1, fim);
}

int main() {
    std::vector<int> v{4, 1, 3, 2, 4, -2};
    quickSort(v, 0, static_cast<int>(v.size()) - 1);
    assert((v == std::vector<int>{-2, 1, 2, 3, 4, 4}));
    for (int x : v) std::cout << x << ' ';
    std::cout << '\n';
}
