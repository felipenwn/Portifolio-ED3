# Insertion e Selection sort

O **Insertion** funciona como organizar cartas na mão. Mantém o início do vetor ordenado e encaixa o próximo valor nesse trecho, deslocando os maiores para a direita. Em `[3, 7, 2]`, guarda o `2`, desloca `7` e `3`, e coloca `2` no início.

Com dados quase ordenados, há pouco a deslocar. Seu melhor caso é Θ(n); médio e pior, Θ(n²). Usa O(1) de memória extra e é estável se deslocar apenas valores estritamente maiores.

O **Selection** procura o menor do trecho restante e o troca com a primeira posição desse trecho. Faz `n(n-1)/2` comparações, independentemente da ordem inicial: Θ(n²) em todos os casos, com O(1) de espaço e no máximo `n-1` trocas.

Poucas trocas não significam estabilidade. Em `[2a, 2b, 1]`, a troca do Selection produz `[1, 2b, 2a]`, invertendo a ordem dos dois registros de chave 2.

O exemplo implementa os dois sobre cópias da mesma entrada. Insertion é uma boa escolha para trechos pequenos ou quase ordenados; Selection pode interessar quando trocar registros é caro, embora as comparações continuem quadráticas.


## Para experimentar

Veja [exemplo.cpp](exemplo.cpp). Os dois devem produzir `2 3 3 5 7`.

Compile dentro desta pasta com:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic exemplo.cpp -o exemplo
```

Execute `./exemplo` no Linux/macOS ou `.\exemplo.exe` no PowerShell do Windows. Os índices mostrados começam em zero.
