# Análise intuitiva de algoritmos

Analisar intuitivamente é estimar como o trabalho cresce conforme aumenta o tamanho da entrada n. Escolha uma operação dominante (comparações, atribuições ou acessos), conte quantas vezes ocorre e ignore constantes ao expressar o crescimento.

## Roteiro
1. Defina o tamanho da entrada.
2. Identifique a operação relevante.
3. Conte sua repetição.
4. Considere melhor, médio e pior caso quando a entrada altera o caminho.

Percorrer um vetor uma vez custa O(n); testar cada par costuma custar O(n²). A busca linear abaixo tem melhor caso O(1) e pior caso O(n).

## Exemplo C++

```cpp
#include <iostream>
#include <vector>
using namespace std;
int busca(const vector<int>& v, int alvo, int& comparacoes) {
    comparacoes = 0;
    for (int i = 0; i < (int)v.size(); ++i) {
        ++comparacoes; // operação dominante
        if (v[i] == alvo) return i;
    }
    return -1;
}
int main() {
    vector<int> v{8, 3, 10, 4, 7}; int c;
    cout << busca(v, 7, c) << " comparacoes=" << c << endl;
}
```

Compile com g++ -std=c++17 exemplo.cpp -o exemplo.
