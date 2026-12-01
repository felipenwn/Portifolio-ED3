#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// 1. Busca Sequencial Padrão: funciona em vetores desordenados ou listas
int buscaSequencial(const vector<int>& a, int x) {
    for (int i = 0; i < (int)a.size(); i++) {
        if (a[i] == x) return i; // Melhor caso: O(1)
    }
    return -1; // Pior caso: O(n)
}

// 2. Busca Sequencial com Sentinela: elimina o teste (i < n) a cada iteração
int buscaSequencialSentinela(vector<int> a, int x) {
    int n = (int)a.size();
    a.push_back(x); // Insere a sentinela no final
    int i = 0;
    while (a[i] != x) {
        i++;
    }
    return (i < n) ? i : -1;
}

// 3. Busca Sequencial Indexada: exige vetor ORDENADO
struct EntradaIndice {
    int chave;   // Primeiro elemento do bloco
    int posicao; // Índice inicial do bloco no vetor original
};

int buscaSequencialIndexada(const vector<int>& a, int x) {
    int n = (int)a.size();
    if (n == 0) return -1;

    // Tamanho ideal de cada bloco: sqrt(n)
    int tamBloco = max(1, (int)sqrt(n));
    vector<EntradaIndice> tabelaIndice;

    // Monta a tabela de índices pulando de bloco em bloco
    for (int i = 0; i < n; i += tamBloco) {
        tabelaIndice.push_back({a[i], i});
    }

    // Caso a chave seja menor que o primeiro elemento do vetor
    if (x < tabelaIndice[0].chave) return -1;

    // Etapa 1: Busca sequencial na tabela de índices para achar o bloco correto
    int blocoAlvo = 0;
    for (int i = 1; i < (int)tabelaIndice.size(); i++) {
        if (tabelaIndice[i].chave <= x) {
            blocoAlvo = i;
        } else {
            break;
        }
    }

    // Etapa 2: Busca sequencial restrita apenas dentro do bloco encontrado
    int inicio = tabelaIndice[blocoAlvo].posicao;
    int fim = min(inicio + tamBloco, n);

    for (int i = inicio; i < fim; i++) {
        if (a[i] == x) return i;
        if (a[i] > x) break; // Interrompe cedo pois o vetor está ordenado
    }

    return -1;
}

int main() {
    // Teste 1: Busca Sequencial (vetor desordenado)
    vector<int> desordenado = {42, 15, 8, 99, 23, 4, 61};
    cout << "Sequencial (23): indice " << buscaSequencial(desordenado, 23) << "\n";
    cout << "Sentinela (99):  indice " << buscaSequencialSentinela(desordenado, 99) << "\n\n";

    // Teste 2: Busca Sequencial Indexada (vetor ordenado)
    vector<int> ordenado = {3, 7, 12, 18, 25, 31, 40, 47, 53, 60, 68, 75, 84, 91, 98, 105};
    cout << "Indexada (68):   indice " << buscaSequencialIndexada(ordenado, 68) << "\n";
    cout << "Indexada (50):   indice " << buscaSequencialIndexada(ordenado, 50) << "\n";

    return 0;
}
