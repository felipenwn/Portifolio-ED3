#include <algorithm>
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

struct EntradaIndice { int maxima, inicio, fim; }; // fim exclusivo

std::vector<EntradaIndice> criarIndice(const std::vector<int>& v, int bloco) {
    if (bloco <= 0) throw std::invalid_argument("Bloco deve ser positivo");
    std::vector<EntradaIndice> indice;
    int n = static_cast<int>(v.size());
    for (int inicio = 0; inicio < n; ) {
        int fim = inicio + std::min(bloco, n - inicio);
        indice.push_back({v[fim - 1], inicio, fim});
        inicio = fim;
    }
    return indice;
}

// Pré-condição: v ordenado e índice correspondente ao estado atual de v.
int buscaIndexada(const std::vector<int>& v,
                  const std::vector<EntradaIndice>& indice, int chave) {
    for (const auto& entrada : indice) {
        if (entrada.maxima < chave) continue;
        for (int i = entrada.inicio; i < entrada.fim && v[i] <= chave; ++i)
            if (v[i] == chave) return i;
        return -1;
    }
    return -1;
}

int main() {
    std::vector<int> v{10, 14, 19, 26, 27, 31, 33, 35, 42, 50};
    auto indice = criarIndice(v, 3);
    std::cout << "Indice de 27: " << buscaIndexada(v, indice, 27) << '\n';
    assert(buscaIndexada(v, indice, 27) == 4);
    assert(buscaIndexada(v, indice, 50) == 9);
    assert(buscaIndexada(v, indice, 28) == -1);
    assert(buscaIndexada({}, criarIndice({}, 3), 1) == -1);
}
