# Heapsort

Um **max-heap** é uma árvore binária completa em que cada pai é maior ou igual aos filhos. Ele pode ficar no próprio vetor: para a posição `i`, os filhos são `2*i+1` e `2*i+2`. A raiz guarda o maior valor, mas o vetor inteiro ainda não está ordenado.

O Heapsort primeiro constrói o heap de baixo para cima. Depois troca a raiz com o último valor do heap, diminui o trecho ativo e ajusta a nova raiz para baixo. A parte final do vetor vai ficando ordenada.

Construir o heap custa Θ(n), porque a maioria dos nós está perto das folhas e desce pouco. As extrações custam até O(log n) cada, dando O(n log n) no total e Θ(n log n) no pior caso. A garantia não depende de escolher um bom pivô.

O ajuste no exemplo é iterativo, então o espaço adicional é O(1). A versão usual não é estável, pois as trocas podem atravessar registros de chave igual. Comparado ao Quicksort, oferece uma garantia melhor no pior caso, mas costuma acessar posições mais distantes da memória.


## Para experimentar

Veja [exemplo.cpp](exemplo.cpp). A saída deve ser `-3 1 4 4 7 9`.

Compile dentro desta pasta com:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic exemplo.cpp -o exemplo
```

Execute `./exemplo` no Linux/macOS ou `.\exemplo.exe` no PowerShell do Windows. Os índices mostrados começam em zero.
