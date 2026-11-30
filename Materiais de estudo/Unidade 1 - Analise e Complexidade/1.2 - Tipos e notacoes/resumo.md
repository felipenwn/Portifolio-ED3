# Tipos de complexidade e notações

Complexidade de tempo estima operações; complexidade de espaço estima memória adicional em função do tamanho n da entrada.

- O(g(n)): limite superior assintótico, frequentemente usado para o pior crescimento.
- Ω(g(n)): limite inferior.
- Θ(g(n)): limite justo, quando superior e inferior têm a mesma ordem.
- Melhor, médio e pior caso descrevem entradas diferentes para o mesmo algoritmo.

Ordens usuais: O(1), O(log n), O(n), O(n log n), O(n²), O(2ⁿ), O(n!). Constantes e termos menores são ignorados. Exemplo: somar todos os itens custa O(n), mas a fórmula de soma de 1 a n tem tempo O(1), supondo inteiros de tamanho fixo.

## Exemplo C++

~~~cpp
#include <iostream>
#include <vector>
using namespace std;
long long soma(const vector<int>& v) { // O(n) tempo, O(1) espaço extra
    long long total = 0;
    for (int x : v) total += x;
    return total;
}
int main() {
    vector<int> v{1, 2, 3, 4, 5};
    cout << soma(v) << endl;
    cout << 5 * 6 / 2 << endl; // fórmula: O(1)
}
~~~
