# Resumo de Aula: Algoritmos de Ordenação Quadráticos O(n²)
**Disciplina:** Estrutura de Dados III  
**Linguagem:** C++  

---

CONCEITOS FUNDAMENTAIS & TEORIA

### 1. O que significa uma Complexidade O(n²)?
A notação **O(n²) (Quadrática)** indica que o número de operações fundamentais (comparações e trocas) cresce proporcionalmente ao **quadrado do número de elementos (n)** da entrada.

* **A Origem Matemática:** A maioria desses algoritmos utiliza dois laços de repetição aninhados (um `for` dentro do outro). Se o laço externo executa `n` vezes e o interno também executa próximo de `n` vezes, o total de iterações é proporcional a `n * n = n²`.
* **Impacto Prático com Entradas Grandes:**
  * Com `n = 1.000` elementos -> ~1.000.000 de operações.
  * Com `n = 100.000` elementos -> ~10.000.000.000 de operações.
  * *Experimento de Aula:* Em vetores muito grandes, algoritmos como o **Bubble Sort chegam a levar cerca de 30 segundos** para executar, enquanto algoritmos eficientes (O(n log n)) resolveriam a mesma lista em milissegundos.

---

### 2. Estabilidade em Algoritmos de Ordenação
A estabilidade define se o algoritmo preserva a ordem relativa de elementos com **chaves de valor igual**.

* **Ordenação Estável:** Se existirem dois elementos iguais na entrada, `A` e `B`, onde `A` aparece antes de `B`, após a ordenação `A` **continuará vindo antes** de `B`.
  * *Exemplo:* Ordenar uma lista de alunos por nota, mantendo quem foi cadastrado primeiro na frente em caso de empate.
* **Ordenação Instável:** A ordem relativa de elementos de mesmo valor **pode ser alterada** durante o processo de troca/seleção.

---

##  OS TRÊS ALGORITMOS EM C++

### 1. Bubble Sort (Ordenação por Bolha)
* **Funcionamento:** Percorre o vetor várias vezes. A cada passagem, compara elementos adjacentes (`vet[j]` e `vet[j+1]`) e os troca se estiverem fora de ordem. O maior elemento "flutua" para o final a cada iteração.
* **Analogia:** Como bolhas de ar subindo em um copo d'água — as maiores sobem primeiro para o topo.
* **Estabilidade:** **Estável** (só troca se for estritamente maior).

```cpp
void bubbleSort(int vet[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (vet[j] > vet[j + 1]) {
                int temp = vet[j];
                vet[j] = vet[j + 1];
                vet[j + 1] = temp;
            }
        }
    }
}
```

---

### 2. Selection Sort (Ordenação por Seleção)
* **Funcionamento:** Divide o vetor em duas partes: ordenada e não ordenada. A cada passo, busca o **menor elemento** do trecho não ordenado e o troca com a primeira posição não ordenada.
* **Analogia:** Escolher a menor carta da sua mão, colocá-la na primeira posição, depois procurar a segunda menor e assim por diante.
* **Estabilidade:** **Instável** (a troca de longa distância pode saltar elementos iguais e inverter suas posições).

```cpp
void selectionSort(int vet[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (vet[j] < vet[min_idx]) {
                min_idx = j;
            }
        }
        int temp = vet[i];
        vet[i] = vet[min_idx];
        vet[min_idx] = temp;
    }
}
```

---

### 3. Insertion Sort (Ordenação por Inserção)
* **Funcionamento:** Constrói a lista ordenada um elemento por vez. Pega o elemento atual (chave) e o **insere na posição correta** entre os elementos já ordenados à sua esquerda, deslocando os maiores para a direita.
* **Analogia:** Organizar cartas de baralho na mão conforme você as recebe da mesa.
* **Estabilidade:** **Estável** (interrompe o deslocamento assim que encontra um valor igual).

```cpp
void insertionSort(int vet[], int n) {
    for (int i = 1; i < n; i++) {
        int chave = vet[i];
        int j = i - 1;
        while (j >= 0 && vet[j] > chave) {
            vet[j + 1] = vet[j];
            j--;
        }
        vet[j + 1] = chave;
    }
}
```

---

## 📊 QUADRO COMPARATIVO PARA PROVA

| Algoritmo | Pior Caso | Melhor Caso | Trocas | Estável? | Observação Chave |
| :--- | :---: | :---: | :---: | :---: | :--- |
| **Bubble Sort** | O(n²) | O(n)* | Muitas | **Sim** | Ineficiente; realiza muitas trocas adjacentes. |
| **Selection Sort** | O(n²) | O(n²) | Poucas (O(n)) | **Não** | Faz pouquíssimas trocas, mas sempre O(n²) comparações. |
| **Insertion Sort** | O(n²) | O(n) | Médias | **Sim** | Muito rápido para vetores pequenos ou quase ordenados. |

*\*Nota: O Bubble Sort atinge O(n) no melhor caso apenas se implementado com uma flag de verificação de trocas.*
