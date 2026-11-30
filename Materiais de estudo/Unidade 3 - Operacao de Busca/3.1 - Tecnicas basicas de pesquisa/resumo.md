# Técnicas básicas de pesquisa

Uma busca recebe uma chave e precisa informar se ela existe e onde está. Antes de escolher o algoritmo, vale perguntar: os dados estão ordenados? Mudam muito? Preciso buscar uma chave exata ou um intervalo? Há acesso direto por índice?

Em um vetor desordenado, a busca sequencial funciona sem preparação e custa O(n) no pior caso. Em um vetor ordenado, a binária reduz o intervalo pela metade e custa O(log n). Ordenar só para fazer uma consulta pode sair mais caro do que percorrer uma vez.

Para muitas consultas, preparar os dados pode compensar: ordenação por comparação mais `q` buscas binárias custa O(n log n + q log n), contra O(qn) para buscas sequenciais. Esse cálculo precisa considerar inserções e atualizações também.

Árvores balanceadas oferecem busca O(log n), ordem e consultas por intervalo. Hash oferece busca exata O(1) esperada com boa dispersão, mas não mantém ordem. Um índice em blocos permite reduzir a parte dos dados que precisa ser lida.

O contrato dos exemplos de busca em vetor é retornar um índice válido ou `-1` quando a chave não existe. Havendo repetidos, não presuma que todo algoritmo retorna o primeiro, a menos que isso esteja escrito.

O programa compara uma busca sequencial na entrada original com uma binária em uma cópia ordenada. O valor procurado é o mesmo; a posição pode mudar porque ordenar altera as posições.


## Para experimentar

Veja [exemplo.cpp](exemplo.cpp). Observe que os índices de 40 são 0 e 3, respectivamente.

Compile dentro desta pasta com:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic exemplo.cpp -o exemplo
```

Execute `./exemplo` no Linux/macOS ou `.\exemplo.exe` no PowerShell do Windows. Os índices mostrados começam em zero.
