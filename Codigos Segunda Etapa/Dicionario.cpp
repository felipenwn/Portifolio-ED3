#include <iostream>
#include <vector>
#include <string>
#include <map>
// *Comentarios com apoio de IA pra documentação


using namespace std;

// =========================================================================
// PARTE 1: Implementação Manual do TAD Dicionário (Chave -> Valor)
// Garante unicidade de chaves e operações básicas: inserir, buscar, remover
// =========================================================================
struct Par {
    string chave;
    int valor;
};

class Dicionario {
private:
    vector<Par> dados;

    // Auxiliar: retorna o índice da chave ou -1 se não existir
    int encontrarIndice(const string& chave) const {
        for (int i = 0; i < (int)dados.size(); i++) {
            if (dados[i].chave == chave) {
                return i;
            }
        }
        return -1;
    }

public:
    // Insere um novo par ou atualiza o valor se a chave já existir
    void inserir(const string& chave, int valor) {
        int idx = encontrarIndice(chave);
        if (idx != -1) {
            dados[idx].valor = valor; // Atualiza (não permite duplicata)
        } else {
            dados.push_back({chave, valor});
        }
    }

    // Busca o valor associado à chave; retorna true se encontrar
    bool buscar(const string& chave, int& valorRetorno) const {
        int idx = encontrarIndice(chave);
        if (idx != -1) {
            valorRetorno = dados[idx].valor;
            return true;
        }
        return false;
    }

    // Remove o par pela chave; retorna true se removido com sucesso
    bool remover(const string& chave) {
        int idx = encontrarIndice(chave);
        if (idx != -1) {
            // Substitui pelo último elemento e reduz o tamanho em O(1)
            dados[idx] = dados.back();
            dados.pop_back();
            return true;
        }
        return false;
    }

    void exibir() const {
        cout << "Dicionario Manual (" << dados.size() << " itens):\n";
        for (const auto& item : dados) {
            cout << "  [" << item.chave << "] -> " << item.valor << "\n";
        }
    }
};

int main() {
    // --- Teste 1: TAD Dicionário Manual ---
    Dicionario dic;
    dic.inserir("matricula_101", 85);
    dic.inserir("matricula_102", 92);
    dic.inserir("matricula_101", 90); // Atualiza valor da chave existente

    dic.exibir();

    int nota;
    if (dic.buscar("matricula_102", nota)) {
        cout << "Busca 'matricula_102': " << nota << "\n";
    }

    dic.remover("matricula_102");
    cout << "Apos remover 'matricula_102':\n";
    dic.exibir();

    cout << "\n----------------------------------------\n\n";

    // --- Teste 2: Dicionário via STL (std::map - Árvore Rubro-Negra) ---
    // Chaves mantidas em ordem crescente, sem duplicatas, custo O(log n)
    map<string, int> dicSTL;
    dicSTL["Carlos"] = 78;
    dicSTL["Ana"] = 95;
    dicSTL["Bruno"] = 88;
    dicSTL["Ana"] = 99; // Sobrescreve sem duplicar a chave

    cout << "Dicionario STL (std::map - ordenado por chave):\n";
    for (const auto& par : dicSTL) {
        cout << "  " << par.first << " => " << par.second << "\n";
    }

    // Busca segura com .find() (evita inserção acidental do operador [])
    auto it = dicSTL.find("Bruno");
    if (it != dicSTL.end()) {
        cout << "Encontrado via find(): " << it->first << " = " << it->second << "\n";
    }

    dicSTL.erase("Carlos");

    return 0;
}
