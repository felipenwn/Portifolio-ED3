#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

void bubbleSort(std::vector<int>& v) {
    for (int fim = static_cast<int>(v.size()) - 1; fim > 0; --fim) {
        bool trocou = false;
        for (int i = 0; i < fim; ++i) {
            if (v[i] > v[i + 1]) {
                std::swap(v[i], v[i + 1]);
                trocou = true;
            }
        }
        if (!trocou) break;
    }
}

int main() {
    std::vector<int> v{5, 1, 4, 2, 2, -1};
    bubbleSort(v);
    for (int x : v) std::cout << x << ' ';
    std::cout << '\n';
    assert((v == std::vector<int>{-1, 1, 2, 2, 4, 5}));
    std::vector<int> vazio;
    bubbleSort(vazio);
    assert(vazio.empty());
}
