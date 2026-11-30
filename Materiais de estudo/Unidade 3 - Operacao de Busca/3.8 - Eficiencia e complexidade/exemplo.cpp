#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

struct Resultado { int indice; int comparacoes; };

Resultado sequencial(const std::vector<int>& v, int chave) {
    int c = 0;
    for (int i = 0; i < static_cast<int>(v.size()); ++i) {
        ++c;
        if (v[i] == chave) return {i, c};
    }
    return {-1, c};
}
Resultado binaria(const std::vector<int>& v, int chave) {
    int inicio = 0, fim = static_cast<int>(v.size()), c = 0;
    while (inicio < fim) {
        int meio = inicio + (fim - inicio) / 2;
        ++c;
        if (v[meio] == chave) return {meio, c};
        ++c;
        if (v[meio] < chave) inicio = meio + 1;
        else fim = meio;
    }
    return {-1, c};
}

int main() {
    std::vector<int> v(1024);
    std::iota(v.begin(), v.end(), 0);
    auto a = sequencial(v, 2000), b = binaria(v, 2000);
    std::cout << "Sequencial: " << a.comparacoes << " comparacoes de chave\n"
              << "Binaria: " << b.comparacoes << " comparacoes de chave\n";
    assert(a.indice == -1 && b.indice == -1);
    assert(a.comparacoes == 1024 && b.comparacoes == 20);
    assert(binaria(v, 0).indice == 0 && sequencial(v, 1023).indice == 1023);
}
