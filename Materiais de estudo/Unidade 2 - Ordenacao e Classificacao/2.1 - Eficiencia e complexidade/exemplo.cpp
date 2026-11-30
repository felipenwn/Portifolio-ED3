#include <cassert>
#include <iostream>
#include <vector>

long long insertionSort(std::vector<int>& v) {
    long long comparacoes = 0;
    for (int i = 1; i < static_cast<int>(v.size()); ++i) {
        int chave = v[i], j = i - 1;
        while (j >= 0) {
            ++comparacoes;
            if (v[j] <= chave) break;
            v[j + 1] = v[j];
            --j;
        }
        v[j + 1] = chave;
    }
    return comparacoes;
}

int main() {
    std::vector<int> ordenado{1, 2, 3, 4}, invertido{4, 3, 2, 1};
    auto a = insertionSort(ordenado), b = insertionSort(invertido);
    std::cout << "Ordenado: " << a << " comparacoes\nInvertido: " << b << '\n';
    assert(a == 3 && b == 6 && ordenado == invertido);
}
