#include <cassert>
#include <climits>
#include <iostream>
#include <vector>

int buscaInterpolacao(const std::vector<int>& v, int chave) {
    int inicio = 0, fim = static_cast<int>(v.size()) - 1;
    while (inicio <= fim && chave >= v[inicio] && chave <= v[fim]) {
        if (v[inicio] == v[fim]) return inicio;
        long long diferenca = static_cast<long long>(chave) - v[inicio];
        long long amplitude = static_cast<long long>(v[fim]) - v[inicio];
        int pos = inicio + static_cast<int>(diferenca * (fim - inicio) / amplitude);
        if (v[pos] == chave) return pos;
        if (v[pos] < chave) inicio = pos + 1;
        else fim = pos - 1;
    }
    return -1;
}

int main() {
    std::vector<int> v{10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
    std::cout << "Indice de 70: " << buscaInterpolacao(v, 70) << '\n';
    assert(buscaInterpolacao(v, 70) == 6);
    assert(buscaInterpolacao(v, 75) == -1);
    assert(buscaInterpolacao({}, 1) == -1);
    assert(buscaInterpolacao({5, 5, 5}, 5) == 0);
    assert(buscaInterpolacao({5, 5, 5}, 6) == -1);
    assert(buscaInterpolacao({INT_MIN, 0, INT_MAX}, 0) == 1);
}
