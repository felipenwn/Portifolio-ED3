# Quicksort

A ideia é escolher um pivô, separar os valores em torno dele e repetir nos dois lados. Depois da partição, o pivô já está na posição final; os lados ainda precisam ser ordenados.

O código usa a partição de Lomuto: escolhe o último valor e reúne à esquerda os menores ou iguais a ele. Em `[4, 1, 3, 2]`, o pivô `2` termina entre `1` e os valores `3, 4`.

Uma partição custa Θ(n). Se os lados ficam equilibrados, há Θ(log n) níveis e o tempo total é Θ(n log n). Com pivôs sempre nas extremidades, surgem trechos de tamanhos `n-1`, `n-2`... e o custo chega a Θ(n²). Escolher sempre o último elemento torna entradas ordenadas e com muitos valores iguais problemáticas. Pivô aleatório reduz a chance de partições ruins, mas o pior caso ainda existe.

A versão recursiva usual gasta O(log n) de pilha em média e O(n) no pior caso. Não usa vetor auxiliar e não é estável. O exemplo prioriza a leitura; bibliotecas usam estratégias mais cuidadosas para controlar os casos ruins.

O resumo antigo na raiz foi mantido: [Resumo Quick Sort](../../../Resumo%20Quick%20Sort).


## Para experimentar

Veja [exemplo.cpp](exemplo.cpp). Teste também uma entrada ordenada e outra só com valores iguais.

Compile dentro desta pasta com:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic exemplo.cpp -o exemplo
```

Execute `./exemplo` no Linux/macOS ou `.\exemplo.exe` no PowerShell do Windows. Os índices mostrados começam em zero.
