#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

// 1. Polynomial Rolling Hash: H(s) = (s[0]*P^0 + s[1]*P^1 + ... + s[n-1]*P^(n-1)) mod M
class StringHash {
private:
    long long P = 31;          // Base prima (>= tamanho do alfabeto)
    long long M = 1000000009;  // Módulo primo grande para evitar colisões
    vector<long long> pref;    // Hashes prefixados
    vector<long long> pot;     // Potências pré-calculadas de P

public:
    StringHash(const string& s) {
        int n = (int)s.size();
        pref.resize(n + 1, 0);
        pot.resize(n + 1, 1);

        for (int i = 0; i < n; i++) {
            pot[i + 1] = (pot[i] * P) % M;
            // Mapeia 'a'->1, 'b'->2... para evitar hash zero em strings como "a" e "aa"
            int val = (s[i] - 'a' + 1);
            pref[i + 1] = (pref[i] + val * pot[i]) % M;
        }
    }

    // Hash da string inteira em O(1)
    long long getHashTotal() const {
        return pref.back();
    }

    // Compara duas substrings de mesmo tamanho [l1..r1] e [l2..r2] em O(1)
    bool substringsIguais(int l1, int r1, int l2, int r2) const {
        int len = r1 - l1 + 1;
        if (len != (r2 - l2 + 1)) return false;

        long long h1 = (pref[r1 + 1] - pref[l1] + M) % M;
        long long h2 = (pref[r2 + 1] - pref[l2] + M) % M;

        // Alinha as potências multiplicando pelo fator de deslocamento
        if (l1 < l2) h1 = (h1 * pot[l2 - l1]) % M;
        else         h2 = (h2 * pot[l1 - l2]) % M;

        return h1 == h2;
    }
};

// Função simples avulsa para hash único de string
long long hashSimples(const string& s) {
    const int p = 31;
    const int m = 1e9 + 9;
    long long valor_hash = 0;
    long long p_pow = 1;

    for (char c : s) {
        valor_hash = (valor_hash + (c - 'a' + 1) * p_pow) % m;
        p_pow = (p_pow * p) % m;
    }
    return valor_hash;
}

int main() {
    string s1 = "algoritmo";
    string s2 = "algoritmo";
    string s3 = "estrutura";

    cout << "Hash('" << s1 << "'): " << hashSimples(s1) << "\n";
    cout << "Hash('" << s2 << "'): " << hashSimples(s2) << "\n";
    cout << "Hash('" << s3 << "'): " << hashSimples(s3) << "\n\n";

    // Exemplo de Rolling Hash comparando substrings em O(1)
    string texto = "banana_banana";
    StringHash sh(texto);
    cout << "Substrings [0..5] e [7..12] iguais? "
         << (sh.substringsIguais(0, 5, 7, 12) ? "Sim" : "Nao") << "\n\n";

    // Exemplo prático com std::unordered_map (Tabela Hash nativa da STL)
    unordered_map<string, int> tabela;
    tabela["ED3"] = 10;
    tabela["SO2"] = 9;
    cout << "Busca O(1) medio na STL: " << tabela["ED3"] << "\n";

    return 0;
}
