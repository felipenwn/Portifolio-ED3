#include <array>
#include <cassert>
#include <iostream>
#include <list>
#include <optional>
#include <string>
#include <utility>

class TabelaHash {
    static constexpr int capacidade = 7;
    std::array<std::list<std::pair<int, std::string>>, capacidade> baldes;
    int indice(int chave) const {
        // Em C++, o resto de um negativo pode ser negativo.
        return (chave % capacidade + capacidade) % capacidade;
    }
public:
    void inserir(int chave, const std::string& valor) {
        auto& balde = baldes[indice(chave)];
        for (auto& par : balde) {
            if (par.first == chave) { par.second = valor; return; }
        }
        balde.emplace_back(chave, valor);
    }
    std::optional<std::string> buscar(int chave) const {
        for (const auto& par : baldes[indice(chave)])
            if (par.first == chave) return par.second;
        return std::nullopt; // Não confunde ausência com string vazia.
    }
    bool remover(int chave) {
        auto& balde = baldes[indice(chave)];
        for (auto it = balde.begin(); it != balde.end(); ++it) {
            if (it->first == chave) { balde.erase(it); return true; }
        }
        return false;
    }
};

int main() {
    TabelaHash tabela;
    tabela.inserir(10, "Teclado");
    tabela.inserir(17, "Mouse"); // Colisão com 10.
    tabela.inserir(17, "Mouse sem fio");
    tabela.inserir(-4, "Cabo"); // Também cai no balde 3.
    assert(tabela.buscar(10).value() == "Teclado");
    assert(tabela.remover(10));
    assert(!tabela.buscar(10));
    assert(tabela.buscar(-4).value() == "Cabo");
    std::cout << "Apos remover 10, a chave 17 continua: "
              << tabela.buscar(17).value() << '\n';
}
