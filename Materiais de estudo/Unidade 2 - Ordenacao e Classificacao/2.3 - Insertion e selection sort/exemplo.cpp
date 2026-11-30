#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

void insertionSort(std::vector<int>& v) {
    for (int i = 1; i < static_cast<int>(v.size()); ++i) {
        int chave = v[i], j = i - 1;
        while (j >= 0 && v[j] > chave) {
            v[j + 1] = v[j];
            --j;
        }
        v[j + 1] = chave;
    }
}

void selectionSort(std::vector<int>& v) {
    for (int i = 0; i < static_cast<int>(v.size()); ++i) {
        int menor = i;
        for (int j = i + 1; j < static_cast<int>(v.size()); ++j)
            if (v[j] < v[menor]) menor = j;
        if (menor != i) std::swap(v[i], v[menor]);
    }
}

int main() {
    std::vector<int> a{7, 3, 5, 2, 3}, b = a;
    insertionSort(a);
    selectionSort(b);
    assert((a == std::vector<int>{2, 3, 3, 5, 7}));
    assert(a == b);
    for (int x : a) std::cout << x << ' ';
    std::cout << '\n';
}
