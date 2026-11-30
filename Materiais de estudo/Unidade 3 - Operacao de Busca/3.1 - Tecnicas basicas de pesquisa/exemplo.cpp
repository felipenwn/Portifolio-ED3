#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

int sequencial(const std::vector<int>& v, int chave) {
    for (int i = 0; i < static_cast<int>(v.size()); ++i)
        if (v[i] == chave) return i;
    return -1;
}
int binaria(const std::vector<int>& v, int chave) {
    int inicio = 0, fim = static_cast<int>(v.size());
    while (inicio < fim) {
        int meio = inicio + (fim - inicio) / 2;
        if (v[meio] == chave) return meio;
        if (v[meio] < chave) inicio = meio + 1;
        else fim = meio;
    }
    return -1;
}

int main() {
    std::vector<int> original{40, 10, 30, 20}, ordenado = original;
    std::sort(ordenado.begin(), ordenado.end());
    std::cout << "Indice de 40 no original: " << sequencial(original, 40)
              << "\nIndice de 40 no ordenado: " << binaria(ordenado, 40) << '\n';
    assert(sequencial(original, 40) == 0 && binaria(ordenado, 40) == 3);
    assert(sequencial(original, 99) == -1 && binaria(ordenado, 99) == -1);
}
