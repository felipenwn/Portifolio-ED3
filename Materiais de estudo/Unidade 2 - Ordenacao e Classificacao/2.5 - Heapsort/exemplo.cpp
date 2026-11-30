#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

void ajustarHeap(std::vector<int>& v, int tamanho, int pai) {
    // Só nós antes de tamanho/2 podem ter filhos.
    while (pai < tamanho / 2) {
        int maior = 2 * pai + 1;
        if (maior + 1 < tamanho && v[maior + 1] > v[maior]) ++maior;
        if (v[pai] >= v[maior]) break;
        std::swap(v[pai], v[maior]);
        pai = maior;
    }
}

void heapSort(std::vector<int>& v) {
    int n = static_cast<int>(v.size());
    for (int i = n / 2 - 1; i >= 0; --i) ajustarHeap(v, n, i);
    for (int fim = n - 1; fim > 0; --fim) {
        std::swap(v[0], v[fim]);
        ajustarHeap(v, fim, 0);
    }
}

int main() {
    std::vector<int> v{9, 4, 7, 1, -3, 4};
    heapSort(v);
    assert((v == std::vector<int>{-3, 1, 4, 4, 7, 9}));
    for (int x : v) std::cout << x << ' ';
    std::cout << '\n';
}
