# Operações de busca em árvores

Em uma **árvore binária de busca (BST)** sem chaves repetidas, todas as chaves à esquerda de um nó são menores e todas à direita são maiores. Buscar é comparar com o nó atual e seguir só um desses caminhos.

Inserindo `40,20,60,10,30,50,70`, buscar 30 passa por 40, depois 20 e chega a 30. A busca custa O(h), sendo `h` a altura. Uma árvore equilibrada tem altura O(log n). Uma BST comum não garante isso: inserir `1,2,3,4,5` produz um caminho com altura O(n).

Inserção também segue um caminho até achar uma posição vazia. O exemplo ignora uma inserção duplicada, mantendo uma única chave. Percorrer **em ordem** (esquerda, nó, direita) visita as chaves em ordem crescente, mas custa Θ(n), pois visita todos os nós.

Na remoção, há três casos: folha, nó com um filho e nó com dois filhos. No último, podemos substituir a chave pela menor da subárvore direita (sucessor) e remover esse sucessor. A remoção custa O(h).

Árvores AVL e rubro-negras mantêm o balanceamento com ajustes, garantindo O(log n) por busca, inserção e remoção. Árvores B/B+ usam vários filhos por nó e são adequadas à organização em páginas. O exemplo é uma BST simples, sem balanceamento, com `unique_ptr` para liberar os nós automaticamente; recursão e percursos usam O(h) de pilha.


## Para experimentar

Veja [exemplo.cpp](exemplo.cpp). Após as três remoções, o percurso deve mostrar `30 50 60 70`.

Compile dentro desta pasta com:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic exemplo.cpp -o exemplo
```

Execute `./exemplo` no Linux/macOS ou `.\exemplo.exe` no PowerShell do Windows. Os índices mostrados começam em zero.
