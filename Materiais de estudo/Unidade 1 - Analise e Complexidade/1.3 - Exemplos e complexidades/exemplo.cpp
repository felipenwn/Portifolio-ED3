#include <cassert>
#include <iostream>
#include <vector>

// Pré-condição: vetor em ordem crescente. Intervalo [inicio, fim).
int busca(const std::vector<int>& v, int alvo) {
    int inicio = 0, fim = static_cast<int>(v.size());
    while (inicio < fim) {
        int meio = inicio + (fim - inicio) / 2;
        if (v[meio] == alvo) return meio;
        if (v[meio] < alvo) inicio = meio + 1;
        else fim = meio;
    }
    return -1;
}

int main() {
    std::vector<int> v{2, 5, 8, 12, 16, 23};
    std::cout << "Indice de 16: " << busca(v, 16) << '\n';
    assert(busca(v, 16) == 4);
    assert(busca(v, 2) == 0 && busca(v, 23) == 5);
    assert(busca(v, 11) == -1 && busca({}, 2) == -1);
}
