# Classificação por cálculo de endereço

Em vez de decidir a posição só comparando dois valores, esses métodos usam informações da própria chave para calcular onde ela deve ir. Isso funciona bem quando conhecemos seu domínio.

No **Counting sort**, contamos quantas vezes cada valor aparece. Para `[3, 1, 3, 0]`, as frequências são `[1, 1, 0, 2]`. As somas acumuladas indicam os limites das posições finais. Percorrer a entrada de trás para frente na distribuição preserva a ordem de chaves iguais.

O custo é Θ(n+k), com `k = maior-menor+1`, e O(n+k) de espaço na versão estável. Um milhão de valores entre 0 e 100 pode funcionar muito bem; poucos valores espalhados entre 0 e um bilhão gastariam memória demais. O exemplo aceita inteiros não negativos de até 1.000.000 e recusa valores fora desse domínio.

O **Radix sort LSD** ordena do dígito menos significativo ao mais significativo. Cada passagem precisa ser estável, para manter a ordem obtida nas anteriores. Com `d` dígitos e base `b`, custa Θ(d(n+b)); no exemplo, `b=10`. Aceita inteiros não negativos.

Também existe **Bucket sort**, que distribui valores por faixas, ordena cada balde e concatena. Sob uma distribuição favorável pode ter tempo esperado linear; se tudo cai no mesmo balde, depende da ordenação interna e pode chegar a Θ(n²) com Insertion.

Calcular um endereço para ordenar tem objetivo diferente de usar uma tabela hash: hash prioriza localizar uma chave e não mantém a ordem dos valores.

Os arquivos anteriores foram preservados: [Couting e Radix](../../../Couting%20e%20Radix) e [Counting-Sort-Aula0x](../../../Counting-Sort-Aula0x).


## Para experimentar

Veja [exemplo.cpp](exemplo.cpp). Os dois algoritmos devem produzir a mesma sequência ordenada.

Compile dentro desta pasta com:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic exemplo.cpp -o exemplo
```

Execute `./exemplo` no Linux/macOS ou `.\exemplo.exe` no PowerShell do Windows. Os índices mostrados começam em zero.
