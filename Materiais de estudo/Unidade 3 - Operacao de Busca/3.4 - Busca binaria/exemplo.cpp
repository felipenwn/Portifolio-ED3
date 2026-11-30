#include <cassert>
#include <iostream>
#include <vector>

int buscaBinaria(const std::vector<int>& v, int chave) {
    int inicio = 0, fim = static_cast<int>(v.size());
    while (inicio < fim) {
        int meio = inicio + (fim - inicio) / 2;
        if (v[meio] < chave) inicio = meio + 1;
        else fim = meio;
    }
    if (inicio < static_cast<int>(v.size()) && v[inicio] == chave) return inicio;
    return -1;
}

int main() {
    std::vector<int> v{10, 20, 30, 30, 30, 60, 70};
    std::cout << "Primeira ocorrencia de 30: " << buscaBinaria(v, 30) << '\n';
    assert(buscaBinaria(v, 30) == 2);
    assert(buscaBinaria(v, 10) == 0 && buscaBinaria(v, 70) == 6);
    assert(buscaBinaria(v, 35) == -1 && buscaBinaria({}, 10) == -1);
}
