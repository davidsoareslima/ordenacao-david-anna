# Análise Experimental

## Como o benchmark foi feito

As medições foram geradas com `make bench`, que compila `src/bench.c` junto com os seis algoritmos usando `gcc -Wall -Wextra -std=c11 -O2` e grava tudo em `docs/resultados.csv`.

Testamos três tipos de entrada:
- **aleatoria:** números gerados com `srand(42)` para manter os dados reproduzíveis;
- **crescente:** vetor já ordenado de `0` até `n - 1`;
- **decrescente:** vetor invertido de `n` até `1`.

Para todos os algoritmos foram usados `n = 1.000, 5.000, 10.000 e 50.000`. Para `n = 500.000` rodamos apenas Merge, Quick e Heap, já que os quadráticos levariam vários minutos. Cada combinação foi executada 5 vezes (sempre copiando o vetor original antes) e o CSV guarda a média do tempo em milissegundos usando `clock()`.

## Tempos para n = 50.000

| Algoritmo | Aleatória (ms) | Crescente (ms) | Decrescente (ms) |
|---|---:|---:|---:|
| Bubble Sort | 7.420,130 | 0,070 | 9.862,517 |
| Selection Sort | 3.137,118 | 3.145,502 | 3.145,470 |
| Insertion Sort | 412,807 | 0,130 | 865,488 |
| Merge Sort | 3,868 | 1,552 | 0,900 |
| Quick Sort | 3,320 | 0,403 | 0,442 |
| Heap Sort | 4,364 | 2,734 | 2,895 |

## Tempos para n = 500.000 (algoritmos avançados)

| Algoritmo | Aleatória (ms) | Crescente (ms) | Decrescente (ms) |
|---|---:|---:|---:|
| Merge Sort | 47,027 | 11,529 | 14,236 |
| Quick Sort | 42,112 | 5,451 | 5,052 |
| Heap Sort | 57,956 | 29,903 | 31,839 |

## Crescimento na prática

Dobrando a entrada aleatória de `5.000` para `10.000` elementos, a razão `T(10.000) / T(5.000)` ficou assim:

| Algoritmo | T(5.000) (ms) | T(10.000) (ms) | Razão T(2n)/T(n) |
|---|---:|---:|---:|
| Bubble Sort | 54,957 | 213,863 | 3,89 |
| Selection Sort | 31,870 | 127,104 | 3,99 |
| Insertion Sort | 7,880 | 28,814 | 3,66 |
| Merge Sort | 0,293 | 0,642 | 2,19 |
| Quick Sort | 0,274 | 0,589 | 2,15 |
| Heap Sort | 0,344 | 0,736 | 2,14 |

Os números batem bem com a teoria:
- **Quadráticos (`O(n²)`):** quando `n` dobra, o tempo sobe perto de 4x. No vetor já ordenado, Bubble (com parada antecipada) e Insertion caem para `O(n)` e terminam em menos de 1 ms mesmo com 50.000 elementos. Já o Selection faz ~1,25 bilhão de comparações nos três cenários e leva praticamente o mesmo tempo (~3,1 s) em todos eles.
- **Avançados (`O(n log n)`):** quando `n` dobra, o tempo sobe pouco mais de 2x. Subindo 10x de `50.000` para `500.000` no caso aleatório, o tempo cresceu cerca de 12x a 13x nos três, ainda na casa dos dezenas de milissegundos.
- **Quick Sort em vetor ordenado/invertido:** como nossa implementação escolhe o pivô no meio (e não na ponta), ele não caiu no pior caso `O(n²)` e acabou sendo o mais rápido nos três cenários.

## Sobre as contagens de comparações e trocas

A struct `Metricas` conta comparações entre elementos do vetor e movimentações/trocas, mas o significado exato de `trocas` varia um pouco de algoritmo para algoritmo:
- **Bubble, Selection, Quick e Heap:** contam trocas efetivas entre duas posições.
- **Insertion:** conta os deslocamentos feitos para abrir espaço para a chave.
- **Merge:** conta as cópias de elementos para o vetor auxiliar e de volta para o vetor original (por isso o número de movimentações dele é sempre maior, mesmo sendo muito rápido).

Os relatórios das ferramentas de qualidade ficam separados em `docs/cppcheck.md`, `docs/cobertura.md` e `docs/perfil.md`.
