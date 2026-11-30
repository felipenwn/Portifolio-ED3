# Busca sequencial indexada

Dividimos dados ordenados em blocos e guardamos um índice menor, com a maior chave e o início de cada bloco. Primeiro localizamos um bloco possível; depois percorremos só esse trecho.

Para `[10,14,19 | 26,27,31 | 33,35,42]`, o índice pode ser `[(19,0), (31,3), (42,6)]`. Ao buscar 27, escolhemos a primeira entrada cuja chave máxima é pelo menos 27: o bloco que começa em 3. Dentro dele, 27 está na posição 4.

Com blocos de tamanho `b`, procurar sequencialmente no índice e no bloco custa O(n/b + b). Escolhendo `b` próximo de √n, obtemos O(√n). Uma busca binária no índice muda para O(log(n/b) + b). O exemplo usa índice sequencial, criado uma vez em O(n), com O(n/b) de espaço. Recriar o índice a cada consulta eliminaria parte da vantagem.

Um **índice denso** guarda entradas para cada registro ou chave de pesquisa, conforme o modelo. Um **esparso** guarda só algumas entradas, como uma por bloco, e depende da organização ordenada dos dados. O índice costuma guardar chaves e endereços, não cópias dos registros inteiros.

Em arquivos, inserir em um bloco cheio pode exigir deslocamentos ou uma **área de overflow** ligada ao bloco. Acumular overflow torna as consultas mais caras; de tempos em tempos é preciso reorganizar os dados. O exemplo trabalha com vetor estático, sem essa área: se os dados mudarem, o índice deve ser reconstruído.

Repetidos são permitidos: escolher o primeiro bloco com máximo suficiente e percorrê-lo do começo encontra a primeira ocorrência. O último bloco pode ter menos elementos que os demais.


## Para experimentar

Veja [exemplo.cpp](exemplo.cpp). A busca por 27 retorna 4; por 28, retorna -1.

Compile dentro desta pasta com:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic exemplo.cpp -o exemplo
```

Execute `./exemplo` no Linux/macOS ou `.\exemplo.exe` no PowerShell do Windows. Os índices mostrados começam em zero.
