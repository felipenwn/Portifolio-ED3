#include <cassert>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

constexpr std::int64_t base = 257, modulo = 1000000007;

std::int64_t hashPolinomial(const std::string& s) {
    std::int64_t hash = 0;
    for (unsigned char c : s) hash = (hash * base + c) % modulo;
    return hash;
}

std::uint64_t djb2(const std::string& s) {
    std::uint64_t hash = 5381;
    // A aritmética sem sinal faz redução módulo 2^64 de forma definida.
    for (unsigned char c : s) hash = hash * 33 + c;
    return hash;
}

std::vector<std::size_t> rabinKarp(const std::string& texto, const std::string& padrao) {
    std::vector<std::size_t> posicoes;
    std::size_t n = texto.size(), p = padrao.size();
    // Convenção: padrão vazio ocorre em todas as fronteiras, inclusive no fim.
    if (p == 0) {
        for (std::size_t i = 0; i <= n; ++i) posicoes.push_back(i);
        return posicoes;
    }
    if (p > n) return posicoes;
    auto alvo = hashPolinomial(padrao);
    std::int64_t janela = 0, potencia = 1;
    for (std::size_t i = 0; i < p; ++i) {
        janela = (janela * base + static_cast<unsigned char>(texto[i])) % modulo;
        if (i + 1 < p) potencia = potencia * base % modulo;
    }
    for (std::size_t i = 0; i <= n - p; ++i) {
        // A comparação real elimina falsos positivos causados por colisão.
        if (janela == alvo && texto.compare(i, p, padrao) == 0) posicoes.push_back(i);
        if (i == n - p) break;
        auto sai = static_cast<unsigned char>(texto[i]);
        auto entra = static_cast<unsigned char>(texto[i + p]);
        janela = (janela - sai * potencia % modulo + modulo) % modulo;
        janela = (janela * base + entra) % modulo;
    }
    return posicoes;
}

int main() {
    for (const std::string& s : {std::string("amor"), std::string("roma")})
        std::cout << s << ": polinomial=" << hashPolinomial(s) << " djb2=" << djb2(s) << '\n';
    auto posicoes = rabinKarp("banana", "ana");
    assert((posicoes == std::vector<std::size_t>{1, 3}));
    assert(rabinKarp("abc", "xyz").empty());
    assert(rabinKarp("ab", "abc").empty());
    assert((rabinKarp("", "") == std::vector<std::size_t>{0}));
    std::cout << "Ocorrencias de ana em banana: ";
    for (auto pos : posicoes) std::cout << pos << ' ';
    std::cout << '\n';
}
