#include <array>
#include <cassert>
#include <iostream>
#include <optional>
#include <string>

class TabelaLinear {
    enum class Estado { Vazia, Ocupada, Removida };
    struct Entrada { int chave = 0; std::string valor; Estado estado = Estado::Vazia; };
    static constexpr int capacidade = 7;
    std::array<Entrada, capacidade> tabela;
    int hash(int chave) const { return (chave % capacidade + capacidade) % capacidade; }
public:
    bool inserir(int chave, const std::string& valor) {
        int primeiraRemovida = -1;
        for (int i = 0; i < capacidade; ++i) {
            int pos = (hash(chave) + i) % capacidade;
            auto& entrada = tabela[pos];
            if (entrada.estado == Estado::Ocupada && entrada.chave == chave) {
                entrada.valor = valor;
                return true;
            }
            if (entrada.estado == Estado::Removida && primeiraRemovida == -1)
                primeiraRemovida = pos;
            if (entrada.estado == Estado::Vazia) {
                int destino = primeiraRemovida == -1 ? pos : primeiraRemovida;
                tabela[destino] = {chave, valor, Estado::Ocupada};
                return true;
            }
        }
        if (primeiraRemovida == -1) return false;
        tabela[primeiraRemovida] = {chave, valor, Estado::Ocupada};
        return true;
    }
    int localizar(int chave) const {
        for (int i = 0; i < capacidade; ++i) {
            int pos = (hash(chave) + i) % capacidade;
            const auto& entrada = tabela[pos];
            if (entrada.estado == Estado::Vazia) return -1;
            if (entrada.estado == Estado::Ocupada && entrada.chave == chave) return pos;
        }
        return -1;
    }
    std::optional<std::string> buscar(int chave) const {
        int pos = localizar(chave);
        if (pos == -1) return std::nullopt;
        return tabela[pos].valor;
    }
    bool remover(int chave) {
        int pos = localizar(chave);
        if (pos == -1) return false;
        tabela[pos].estado = Estado::Removida;
        return true;
    }
};

int main() {
    TabelaLinear tabela;
    assert(tabela.inserir(10, "Teclado"));
    assert(tabela.inserir(17, "Mouse"));
    assert(tabela.remover(10));
    assert(tabela.buscar(17).value() == "Mouse");
    // Precisa atualizar 17 mesmo havendo uma lápide antes dele.
    assert(tabela.inserir(17, "Mouse novo"));
    assert(tabela.inserir(24, "Monitor"));
    assert(tabela.remover(17) && !tabela.buscar(17));
    std::cout << "Chave 24 apos colisoes e remocoes: " << tabela.buscar(24).value() << '\n';
    TabelaLinear cheia;
    for (int i = 0; i < 7; ++i) assert(cheia.inserir(i, "item"));
    assert(!cheia.inserir(99, "sem espaco") && !cheia.buscar(99));
    assert(cheia.remover(3) && cheia.inserir(99, "reutilizado"));
}
