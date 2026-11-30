# Eficiência e complexidade da classificação

Ordenar é colocar registros em uma ordem definida por uma chave. Se duas pessoas têm a mesma nota, por exemplo, podemos querer preservar a ordem em que elas apareceram. Essa propriedade se chama **estabilidade**.

Não basta escolher quem tem o menor tempo na tabela: tamanho da entrada, memória disponível, faixa dos valores e dados quase ordenados também mudam a escolha.

| Algoritmo | Melhor tempo | Tempo médio | Pior tempo | Espaço adicional | Estável na versão usual? |
|---|---|---|---|---|---|
| Bubble com parada antecipada | Θ(n) | Θ(n²) | Θ(n²) | O(1) | Sim |
| Insertion | Θ(n) | Θ(n²) | Θ(n²) | O(1) | Sim |
| Selection | Θ(n²) | Θ(n²) | Θ(n²) | O(1) | Não |
| Quicksort | Θ(n log n) | Θ(n log n) | Θ(n²) | O(log n) médio; O(n) pior, na recursão usual | Não |
| Heapsort | O(n log n) | Θ(n log n) | Θ(n log n) | O(1), com ajuste iterativo | Não |
| Counting | Θ(n + k) | Θ(n + k) | Θ(n + k) | O(n + k), na versão estável | Sim |
| Radix com Counting estável | Θ(d(n + b)) | Θ(d(n + b)) | Θ(d(n + b)) | O(n + b) | Sim |

`k` é o intervalo de chaves do Counting; `d`, a quantidade de dígitos; `b`, a base do Radix. Médias dependem da distribuição das entradas. Dados já ordenados favorecem o Insertion, mas prejudicam o Quicksort que escolhe sempre o último elemento como pivô.

Ordenações baseadas apenas em comparações têm limite inferior Ω(n log n) no pior caso geral. Counting e Radix exploram outras informações das chaves e por isso não contradizem esse limite.

No exemplo, o mesmo Insertion faz três comparações para quatro valores ordenados e seis para os mesmos valores invertidos. Medir comparações ajuda a enxergar a análise sem depender do relógio do computador.


## Para experimentar

Veja [exemplo.cpp](exemplo.cpp). Mude a ordem inicial e compare o número de comparações.

Compile dentro desta pasta com:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic exemplo.cpp -o exemplo
```

Execute `./exemplo` no Linux/macOS ou `.\exemplo.exe` no PowerShell do Windows. Os índices mostrados começam em zero.
