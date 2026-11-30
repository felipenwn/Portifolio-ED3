# Dicionários e tabelas hash

Um dicionário guarda pares **chave → valor**: matrícula → aluno, código → produto. A chave identifica um registro; inserir uma chave que já existe pode atualizar o valor, conforme o contrato escolhido. Buscar não deveria criar um registro novo por acidente.

O dicionário é um TAD: define operações como inserir, buscar e remover. A tabela hash é uma implementação possível. Também podemos usar um vetor ou uma árvore.

| Implementação | Busca | Inserção mantendo chaves únicas | Remoção |
|---|---|---|---|
| Vetor não ordenado | O(n) | O(n), para verificar duplicatas | O(n) |
| Vetor ordenado | O(log n) | O(n), pelos deslocamentos | O(n) |
| Árvore balanceada | O(log n) | O(log n) | O(log n) |
| Tabela hash bem dimensionada | O(1) esperado | O(1) esperado amortizado | O(1) esperado |

Acrescentar ao fim de um vetor pode ser O(1) amortizado se a chave nova já foi validada. Na tabela hash, o pior caso de uma operação pode chegar a O(n). Os custos da tabela consideram chaves de tamanho constante; calcular o hash de uma string de comprimento L custa O(L).

## Como a tabela encontra a posição

Uma função calcula um índice entre 0 e `m-1`. Pelo método da divisão, `h(k)=k mod m`. Em uma tabela de tamanho 7, `10` e `17` caem na posição 3. Isso é uma **colisão**, não significa que as chaves são iguais.

No **encadeamento separado**, cada posição guarda uma coleção de pares. Na busca, percorremos só o balde calculado e comparamos as chaves. No **endereçamento aberto**, todos os pares ficam no vetor e outra posição é procurada por sondagem; esse caso está em [3.7 - Espalhamento](../../Unidade%203%20-%20Operacao%20de%20Busca/3.7%20-%20Espalhamento/resumo.md).

O fator de carga é `α=n/m`. No encadeamento pode ultrapassar 1. Quanto maior, mais pares por balde. O **rehashing** cria uma tabela maior e redistribui todos os registros: mudar `m` altera os índices. Uma expansão custa O(n); expansões geométricas permitem custo amortizado baixo sob boa dispersão.

No método da multiplicação, `h(k)=floor(m * frac(k*A))`, com `0<A<1`. Uma boa função deve ser determinística, rápida e distribuir bem as chaves reais. Usar tamanho primo não corrige uma função ruim.

Em C++, `std::unordered_map` oferece dicionário por hash; `std::map` mantém as chaves ordenadas com operações O(log n). Para consultar sem inserir, use `find`: `mapa[chave]` insere um valor padrão se a chave não existir.

O exemplo monta o encadeamento manualmente, permite atualização e remoção e aceita chaves negativas. A capacidade fica fixa em 7 para deixar as colisões visíveis; ele não implementa rehashing.


## Para experimentar

Veja [exemplo.cpp](exemplo.cpp). As chaves 10, 17 e -4 colidem, mas seus valores continuam independentes.

Compile dentro desta pasta com:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic exemplo.cpp -o exemplo
```

Execute `./exemplo` no Linux/macOS ou `.\exemplo.exe` no PowerShell do Windows. Os índices mostrados começam em zero.
