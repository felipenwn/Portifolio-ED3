#include <cassert>
#include <iostream>
#include <vector>

int busca(const std::vector<int>& v, int alvo, int& comparacoes) {
    comparacoes = 0;
    for (int i = 0; i < static_cast<int>(v.size()); ++i) {
        ++comparacoes; // Conta apenas as comparações de chaves.
        if (v[i] == alvo) return i;
    }
    return -1;
}

int main() {
    std::vector<int> v{8, 3, 10, 4, 7};
    int c = 0;
    int pos = busca(v, 8, c);
    std::cout << "Primeiro elemento: indice=" << pos << " comparacoes=" << c << '\n';
    assert(pos == 0 && c == 1);
    pos = busca(v, 7, c);
    std::cout << "Ultimo elemento: indice=" << pos << " comparacoes=" << c << '\n';
    assert(pos == 4 && c == 5);
    assert(busca(v, 99, c) == -1 && c == 5);
    assert(busca({}, 99, c) == -1 && c == 0);
}
