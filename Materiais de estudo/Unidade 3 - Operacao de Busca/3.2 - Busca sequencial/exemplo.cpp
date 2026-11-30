#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

int buscaSentinela(std::vector<int>& v, int chave) {
    int n = static_cast<int>(v.size());
    v.push_back(chave);
    int i = 0;
    while (v[i] != chave) ++i;
    v.pop_back();
    return i < n ? i : -1;
}
int autoOrganizar(std::vector<int>& v, int chave, bool moverFrente) {
    for (int i = 0; i < static_cast<int>(v.size()); ++i) {
        if (v[i] != chave) continue;
        if (moverFrente) {
            std::rotate(v.begin(), v.begin() + i, v.begin() + i + 1);
            return 0; // Nova posição após reorganizar.
        }
        if (i > 0) { std::swap(v[i], v[i - 1]); return i - 1; }
        return i;
    }
    return -1;
}

int main() {
    std::vector<int> v{15, 42, 8, 23, 4}, original = v;
    std::cout << "Sentinela, indice de 23: " << buscaSentinela(v, 23) << '\n';
    assert(buscaSentinela(v, 99) == -1 && v == original);
    std::vector<int> vazio;
    assert(buscaSentinela(vazio, 3) == -1 && vazio.empty());
    auto frente = v, transposicao = v;
    assert(autoOrganizar(frente, 23, true) == 0 && frente[0] == 23);
    assert(autoOrganizar(transposicao, 23, false) == 2 && transposicao[2] == 23);
    std::cout << "Mover para frente: ";
    for (int x : frente) std::cout << x << ' ';
    std::cout << '\n';
}
