#include <cassert>
#include <iostream>
#include <memory>
#include <vector>

struct No {
    int chave;
    std::unique_ptr<No> esquerda, direita;
    explicit No(int valor) : chave(valor) {}
};

void inserir(std::unique_ptr<No>& raiz, int chave) {
    if (!raiz) { raiz = std::make_unique<No>(chave); return; }
    if (chave < raiz->chave) inserir(raiz->esquerda, chave);
    else if (chave > raiz->chave) inserir(raiz->direita, chave);
}

bool buscar(const No* raiz, int chave) {
    while (raiz) {
        if (chave == raiz->chave) return true;
        raiz = chave < raiz->chave ? raiz->esquerda.get() : raiz->direita.get();
    }
    return false;
}

bool remover(std::unique_ptr<No>& raiz, int chave) {
    if (!raiz) return false;
    if (chave < raiz->chave) return remover(raiz->esquerda, chave);
    if (chave > raiz->chave) return remover(raiz->direita, chave);
    if (!raiz->esquerda) {
        auto substituto = std::move(raiz->direita);
        raiz = std::move(substituto);
    } else if (!raiz->direita) {
        auto substituto = std::move(raiz->esquerda);
        raiz = std::move(substituto);
    } else {
        No* sucessor = raiz->direita.get();
        while (sucessor->esquerda) sucessor = sucessor->esquerda.get();
        raiz->chave = sucessor->chave;
        remover(raiz->direita, sucessor->chave);
    }
    return true;
}

void emOrdem(const No* raiz, std::vector<int>& saida) {
    if (!raiz) return;
    emOrdem(raiz->esquerda.get(), saida);
    saida.push_back(raiz->chave);
    emOrdem(raiz->direita.get(), saida);
}

int main() {
    std::unique_ptr<No> raiz;
    for (int x : {40, 20, 60, 10, 30, 50, 70}) inserir(raiz, x);
    assert(buscar(raiz.get(), 30) && !buscar(raiz.get(), 99));
    assert(remover(raiz, 10)); // Folha.
    assert(remover(raiz, 20)); // Um filho.
    assert(remover(raiz, 40)); // Dois filhos.
    std::vector<int> valores;
    emOrdem(raiz.get(), valores);
    assert((valores == std::vector<int>{30, 50, 60, 70}));
    for (int x : valores) std::cout << x << ' ';
    std::cout << '\n';
}
