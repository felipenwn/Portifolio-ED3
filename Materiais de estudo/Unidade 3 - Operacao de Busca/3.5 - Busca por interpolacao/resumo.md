# Busca por interpolação

A busca binária escolhe o meio pela posição. A interpolação estima a posição usando os valores dos extremos. Em uma lista de números de 10 em 10, procurar 90 sugere olhar perto do fim.

Para um intervalo inclusivo `[inicio,fim]`, usamos:

```text
pos = inicio + (chave-v[inicio]) * (fim-inicio) / (v[fim]-v[inicio])
```

Depois de comparar, descartamos o lado que não pode conter a chave. A entrada precisa estar ordenada. Distribuição aproximadamente uniforme favorece as estimativas, com O(log log n) esperado sob esse modelo; no pior caso, o custo é O(n). O melhor é O(1), e a versão iterativa usa O(1) de espaço.

Três cuidados evitam erros: testar o intervalo antes de acessar os extremos, tratar extremos iguais para não dividir por zero e ampliar os operandos **antes** da subtração e multiplicação. Converter apenas depois de `chave-v[inicio]` é tarde se essa subtração já estourou.

O exemplo usa `long long` nas contas, considerando `int` de 32 bits e quantidade de elementos representável em `int`. Assim também aceita valores negativos e os extremos desse tipo. Pode retornar qualquer ocorrência quando há repetidos.


## Para experimentar

Veja [exemplo.cpp](exemplo.cpp). Compare uma sequência uniforme com outra em que os valores dão saltos grandes.

Compile dentro desta pasta com:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic exemplo.cpp -o exemplo
```

Execute `./exemplo` no Linux/macOS ou `.\exemplo.exe` no PowerShell do Windows. Os índices mostrados começam em zero.
