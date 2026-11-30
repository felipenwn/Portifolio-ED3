#include <algorithm>
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

void countingSort(std::vector<int>& v) {
    if (v.empty()) return;
    int maior = *std::max_element(v.begin(), v.end());
    if (*std::min_element(v.begin(), v.end()) < 0 || maior > 1000000)
        throw std::invalid_argument("Counting: use valores entre 0 e 1000000");
    std::vector<int> contagem(maior + 1, 0), saida(v.size());
    for (int x : v) ++contagem[x];
    for (int i = 1; i <= maior; ++i) contagem[i] += contagem[i - 1];
    for (int i = static_cast<int>(v.size()) - 1; i >= 0; --i)
        saida[--contagem[v[i]]] = v[i];
    v.swap(saida);
}

void radixSort(std::vector<int>& v) {
    if (v.empty()) return;
    if (*std::min_element(v.begin(), v.end()) < 0)
        throw std::invalid_argument("Radix: use inteiros nao negativos");
    int maior = *std::max_element(v.begin(), v.end());
    std::vector<int> saida(v.size());
    // long long evita estouro ao passar do último dígito de um int.
    for (long long exp = 1; maior / exp > 0; exp *= 10) {
        int contagem[10]{};
        for (int x : v) ++contagem[(x / exp) % 10];
        for (int i = 1; i < 10; ++i) contagem[i] += contagem[i - 1];
        for (int i = static_cast<int>(v.size()) - 1; i >= 0; --i) {
            int digito = static_cast<int>((v[i] / exp) % 10);
            saida[--contagem[digito]] = v[i];
        }
        v.swap(saida);
    }
}

int main() {
    std::vector<int> a{170, 45, 75, 90, 802, 24, 2, 66, 0, 45}, b = a;
    countingSort(a);
    radixSort(b);
    assert(a == b && std::is_sorted(a.begin(), a.end()));
    for (int x : a) std::cout << x << ' ';
    std::cout << '\n';
}
