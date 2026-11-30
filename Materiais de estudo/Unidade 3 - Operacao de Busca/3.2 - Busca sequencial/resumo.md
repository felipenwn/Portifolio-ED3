# Busca sequencial

Percorremos um elemento por vez até encontrar a chave ou terminar os dados. Funciona em vetores e listas, sem exigir ordenação. Se a chave está no início, o custo é Θ(1); se está no fim ou não existe, Θ(n). Com sucesso e posições igualmente prováveis, a média é `(n+1)/2` comparações de chaves.

Se o vetor está ordenado, podemos parar ao encontrar um valor maior que a chave. Isso economiza comparações em algumas consultas sem mudar o pior caso O(n).

## Sentinela

Colocar uma cópia da chave após o último elemento garante que o laço encontrará algo. Assim, o laço só testa a igualdade; ao sair, verifica se encontrou um dado real ou a sentinela. Continua O(n): é uma mudança no trabalho por iteração.

É obrigatório ter espaço válido para a sentinela. No exemplo, `push_back` cria esse espaço e `pop_back` remove depois; o conteúdo original é preservado. Uma realocação do vetor pode custar O(n) e invalidar referências antigas, por isso não se deve prometer que essa versão será sempre mais rápida. A memória lógica extra é um elemento; a expansão da capacidade pode reservar O(n) de memória.

## Auto-organização

Quando certas chaves são consultadas repetidamente, podemos aproximá-las do começo. **Mover para a frente** leva o elemento encontrado à primeira posição; **transposição** troca apenas com o anterior. Podem melhorar o comportamento de acessos frequentes, mas o pior caso continua O(n), e a ordem dos dados muda. Não use essas estratégias se as posições precisarem permanecer fixas.

O exemplo mostra as duas estratégias e a sentinela, inclusive para chave ausente e vetor vazio.


## Para experimentar

Veja [exemplo.cpp](exemplo.cpp). A sentinela encontra 23 no índice 3; mover para a frente muda esse índice para 0.

Compile dentro desta pasta com:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic exemplo.cpp -o exemplo
```

Execute `./exemplo` no Linux/macOS ou `.\exemplo.exe` no PowerShell do Windows. Os índices mostrados começam em zero.
