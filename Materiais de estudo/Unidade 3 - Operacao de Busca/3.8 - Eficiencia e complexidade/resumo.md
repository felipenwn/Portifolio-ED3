# Eficiência e complexidade das buscas

O custo de buscar depende tanto do algoritmo quanto da organização dos dados. Ter o vetor ordenado permite descartar intervalos; manter uma árvore equilibrada limita a altura; distribuir bem as chaves evita cadeias de colisões longas.

| Método | Condição | Custo por consulta | Espaço adicional da organização |
|---|---|---|---|
| Sequencial | Nenhuma ordenação | O(n) pior; O(1) melhor | O(1) |
| Sequencial indexada | Dados ordenados e índice válido | O(n/b + b), com índice sequencial | O(n/b) para o índice |
| Binária | Ordenação e acesso direto | O(log n) pior | O(1) na versão iterativa |
| Interpolação | Ordenação; distribuição uniforme favorece | O(log log n) esperado sob uniformidade; O(n) pior | O(1) |
| BST comum | Propriedade de busca | O(h), podendo chegar a O(n) | O(n) em nós |
| Árvore balanceada | Balanceamento mantido | O(log n) pior | O(n) em nós |
| Tabela hash | Boa dispersão e carga controlada | O(1) esperado; O(n) pior com m proporcional a n | O(n+m) com encadeamento |

O espaço da tabela descreve a estrutura mantida, não só a memória temporária de uma consulta. Nos métodos iterativos, a consulta em si pode usar O(1); inserção e remoção também têm custos de manutenção que precisam entrar na escolha.

## O que a notação deixa de fora

Comparar duas chaves inteiras de tamanho fixo pode ser tratado como O(1). Comparar textos ou calcular seu hash depende do comprimento. Acesso à memória, cache e leitura de páginas em disco também mudam o tempo observado, mesmo com a mesma ordem assintótica.

Uma consulta isolada pode favorecer a busca sequencial; milhares de consultas podem justificar ordenar ou construir um índice. Não inclua o custo da preparação em uma medição e o esconda na outra. Rehashing e reorganização de índices precisam ser contabilizados, mesmo que aconteçam só às vezes.

O exemplo conta **comparações entre chave e elemento**, e não tempo de execução. Em 1.024 valores ordenados, buscar um ausente maior que todos faz a sequencial examinar 1.024 valores; a binária do exemplo examina 10 posições. Em cada posição, ela pode realizar dois testes de chave. Isso não significa que será exatamente 102 vezes mais rápida: as operações executadas são diferentes.


## Para experimentar

Veja [exemplo.cpp](exemplo.cpp). A saída esperada é 1.024 comparações na sequencial e 20 na binária.

Compile dentro desta pasta com:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic exemplo.cpp -o exemplo
```

Execute `./exemplo` no Linux/macOS ou `.\exemplo.exe` no PowerShell do Windows. Os índices mostrados começam em zero.
