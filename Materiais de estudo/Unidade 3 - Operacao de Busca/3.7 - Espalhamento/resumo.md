# Espalhamento e tratamento de colisões

Espalhamento (hashing) transforma uma chave em um índice da tabela. Colisões são esperadas: duas chaves diferentes podem ter o mesmo índice. A busca precisa comparar a chave armazenada, além do hash.

O encadeamento já foi implementado em [2.7 - Dicionários e tabelas hash](../../Unidade%202%20-%20Ordenacao%20e%20Classificacao/2.7%20-%20Dicionarios%20e%20tabelas%20hash/resumo.md). Aqui o exemplo usa **endereçamento aberto com sondagem linear**: se a posição está ocupada, tenta a seguinte, voltando ao início quando necessário.

| Técnica | Posições tentadas | Cuidado |
|---|---|---|
| Linear | `(h(k)+i) mod m` | Forma blocos de posições ocupadas: agrupamento primário |
| Quadrática | `(h(k)+c1*i+c2*i²) mod m` | Depende dos parâmetros e pode não visitar toda a tabela |
| Duplo hashing | `(h1(k)+i*h2(k)) mod m` | O salto deve ser não nulo e coprimo de `m` |

Na sondagem, remover não pode simplesmente marcar a posição como nunca usada. Se 10 e 17 colidem e apagamos 10, ainda precisamos passar por essa posição para achar 17. Por isso usamos três estados: **vazia**, **ocupada** e **removida** (lápide).

A busca para ao achar uma posição nunca usada ou após examinar a capacidade inteira. A inserção pode reutilizar uma lápide, mas precisa continuar procurando a chave antes, para não criar duplicatas. O código limita as tentativas, inclusive com tabela cheia.

Aqui `α=n/m` não pode ultrapassar 1. Na prática, é bom expandir antes de chegar perto de 1; lápides acumuladas também aumentam o custo. Sob boa dispersão e carga controlada, o custo esperado é O(1), e com expansões fica amortizado para inserções. No pior caso, uma operação percorre O(m) posições; com capacidade proporcional a n, é O(n). Este exemplo tem capacidade fixa para mostrar a mecânica e retorna `false` se não couber uma chave nova.

## Chaves de texto

Somar códigos de caracteres ignora a ordem: `amor` e `roma` sempre colidem nessa soma. Um hash **polinomial** considera a posição. A forma usada no complemento é `h = (h*base + byte) mod M`, equivalente a atribuir potências maiores aos caracteres mais à esquerda. `djb2` usa `h=h*33+byte`, começando em 5381.

Calcular esses hashes custa O(L), sendo L o número de bytes da string. Hashes iguais não provam igualdade dos textos. O complemento [string_hashing.cpp](string_hashing.cpp) mostra os dois métodos e **Rabin-Karp**, que atualiza o hash de uma janela em O(1) e confirma os caracteres quando os hashes batem. Com poucas colisões/candidatos, é comum O(N+P); com muitas verificações, inclusive muitas ocorrências, pode chegar a O(NP), para texto de tamanho N e padrão de tamanho P.

Os exemplos de string trabalham com bytes: em UTF-8, posição de byte não é necessariamente posição de caractere. Esses hashes são didáticos e não servem para armazenar senhas. Para compilar o complemento, troque `exemplo.cpp` por `string_hashing.cpp` no comando abaixo.


## Para experimentar

Veja [exemplo.cpp](exemplo.cpp). A busca por 24 deve continuar funcionando após as remoções anteriores.

Compile dentro desta pasta com:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic exemplo.cpp -o exemplo
```

Execute `./exemplo` no Linux/macOS ou `.\exemplo.exe` no PowerShell do Windows. Os índices mostrados começam em zero.
