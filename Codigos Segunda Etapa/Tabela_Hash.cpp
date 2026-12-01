#include <iostream>
#include <vector>
#include <list>

using namespace std;

// 1. Tabela Hash com Encadeamento (Chaining) - Método da Divisão: h(k) = k mod M
class HashEncadeamento {
private:
    int M;
    vector<list<int>> tabela;

    int hash(int chave) const {
        return ((chave % M) + M) % M; // Garante índice positivo
    }

public:
    HashEncadeamento(int tamanho) : M(tamanho), tabela(tamanho) {}

    void inserir(int chave) {
        int idx = hash(chave);
        for (int x : tabela[idx]) {
            if (x == chave) return; // Evita duplicatas
        }
        tabela[idx].push_back(chave);
    }

    bool buscar(int chave) const {
        int idx = hash(chave);
        for (int x : tabela[idx]) {
            if (x == chave) return true;
        }
        return false;
    }

    bool remover(int chave) {
        int idx = hash(chave);
        for (auto it = tabela[idx].begin(); it != tabela[idx].end(); ++it) {
            if (*it == chave) {
                tabela[idx].erase(it);
                return true;
            }
        }
        return false;
    }

    void exibir() const {
        for (int i = 0; i < M; i++) {
            cout << "[" << i << "]: ";
            for (int x : tabela[i]) cout << x << " -> ";
            cout << "NULL\n";
        }
    }
};

// 2. Tabela Hash com Endereçamento Aberto (Sondagem Linear)
class HashSondagemLinear {
private:
    int M;
    vector<int> tabela;
    vector<int> estado; // 0 = VAZIO, 1 = OCUPADO, 2 = REMOVIDO (tombstone)

    int hash(int chave) const {
        return ((chave % M) + M) % M;
    }

public:
    HashSondagemLinear(int tamanho) : M(tamanho), tabela(tamanho, -1), estado(tamanho, 0) {}

    bool inserir(int chave) {
        int idx = hash(chave);
        for (int i = 0; i < M; i++) {
            int pos = (idx + i) % M;
            if (estado[pos] == 1 && tabela[pos] == chave) return false; // Já existe
            if (estado[pos] != 1) { // Slot vazio ou removido
                tabela[pos] = chave;
                estado[pos] = 1;
                return true;
            }
        }
        return false; // Tabela cheia
    }

    int buscar(int chave) const {
        int idx = hash(chave);
        for (int i = 0; i < M; i++) {
            int pos = (idx + i) % M;
            if (estado[pos] == 0) return -1; // Slot nunca usado interrompe a busca
            if (estado[pos] == 1 && tabela[pos] == chave) return pos;
        }
        return -1;
    }
};

int main() {
    // Chaves exatas da questão dissertativa da Prova 03 (M = 9)
    vector<int> chaves = {5, 28, 19, 15, 20, 33, 12, 17, 10};

    cout << "=== Encadeamento (h(k) = k mod 9) ===\n";
    HashEncadeamento hChain(9);
    for (int k : chaves) hChain.inserir(k);
    hChain.exibir();

    cout << "\n=== Sondagem Linear (M = 11) ===\n";
    HashSondagemLinear hLinear(11);
    for (int k : chaves) hLinear.inserir(k);
    cout << "Posicao da chave 19: " << hLinear.buscar(19) << "\n";
    cout << "Posicao da chave 99: " << hLinear.buscar(99) << "\n";

    return 0;
}
