#include <iostream>
#include <vector>

using namespace std;

// Busca por Interpolação: exige vetor ORDENADO (idealmente uniformemente distribuído)
int buscaInterpolacao(const vector<int>& a, int x) {
    int lo = 0;
    int hi = (int)a.size() - 1;

    while (lo <= hi && x >= a[lo] && x <= a[hi]) {
        // Caso base: subvetor com elementos iguais (evita divisão por zero)
        if (a[lo] == a[hi]) {
            return (a[lo] == x) ? lo : -1;
        }

        // Fórmula de estimativa proporcional (uso de long long evita overflow)
        int pos = lo + (int)(((long long)(x - a[lo]) * (hi - lo)) / (a[hi] - a[lo]));

        if (a[pos] == x) {
            return pos;
        }
        if (a[pos] < x) {
            lo = pos + 1;
        } else {
            hi = pos - 1;
        }
    }
    return -1;
}

int main() {
    // Vetor ordenado com distribuição aproximadamente uniforme
    vector<int> a = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};

    cout << "Busca por 70: indice " << buscaInterpolacao(a, 70) << "\n";
    cout << "Busca por 10: indice " << buscaInterpolacao(a, 10) << "\n";
    cout << "Busca por 55: indice " << buscaInterpolacao(a, 55) << "\n";

    return 0;
}
