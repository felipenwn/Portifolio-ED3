# Bubble sort

O Bubble compara vizinhos e troca quando o da esquerda é maior. Ao terminar uma passagem, o maior valor do trecho percorrido fica no final. A próxima passagem pode ignorar essa posição.

Com `[5, 1, 4, 2]`, a primeira passagem faz `[1, 5, 4, 2]`, depois `[1, 4, 5, 2]` e termina em `[1, 4, 2, 5]`. Ainda falta ordenar o começo.

A variável `trocou` permite encerrar quando uma passagem inteira não faz trocas. Assim, o melhor caso é Θ(n), para um vetor já ordenado; o médio e o pior são Θ(n²). Sem essa parada, até o vetor ordenado exige Θ(n²) comparações.

Usa O(1) de espaço extra. É estável porque só troca se `v[i] > v[i+1]`: elementos iguais não passam um pelo outro. Serve para entender ordenação, mas costuma fazer trocas demais em entradas grandes.


## Para experimentar

Veja [exemplo.cpp](exemplo.cpp). A saída deve ser `-1 1 2 2 4 5`.

Compile dentro desta pasta com:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic exemplo.cpp -o exemplo
```

Execute `./exemplo` no Linux/macOS ou `.\exemplo.exe` no PowerShell do Windows. Os índices mostrados começam em zero.
