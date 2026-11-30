# Busca binária

Em dados ordenados, olhar o meio permite descartar metade do intervalo. Se a chave é maior que o valor central, só pode estar à direita; se é menor, só pode estar à esquerda.

Em `[10,20,30,40,50,60,70]`, buscar 60 começa em 40. Descartamos o início e encontramos 60 no trecho da direita. O custo por consulta é O(log n) no pior caso e O(1) no melhor, se acertar de primeira. A versão iterativa usa O(1) de memória adicional.

O exemplo usa **lower bound**: mantém um intervalo `[inicio,fim)` e encontra o primeiro valor maior ou igual à chave. Ao terminar, verifica se o valor é igual. Isso garante a primeira ocorrência se houver repetidos. Diferente da versão que retorna ao primeiro acerto, essa variante continua reduzindo o intervalo e tem Θ(log n) passos para entradas não vazias, mesmo se o primeiro meio já for igual.

Calcular `inicio + (fim-inicio)/2` evita somar os dois extremos. O intervalo com fim exclusivo também trata naturalmente o vetor vazio. Os exemplos usam índices `int`, adequados a vetores didáticos com tamanho representável nesse tipo.

Ordenar os dados tem seu próprio custo e muda posições. Em listas encadeadas, chegar ao meio exige percorrer nós: a redução do número de comparações não garante O(log n) de tempo total.


## Para experimentar

Veja [exemplo.cpp](exemplo.cpp). A primeira ocorrência de 30 deve estar no índice 2.

Compile dentro desta pasta com:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic exemplo.cpp -o exemplo
```

Execute `./exemplo` no Linux/macOS ou `.\exemplo.exe` no PowerShell do Windows. Os índices mostrados começam em zero.
