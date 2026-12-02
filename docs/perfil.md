# Perfilamento (gprof)

O perfilamento foi feito com `make profile`, que compila o `sort_main` com `-O0 -g -pg`, executa os seis algoritmos em vetores aleatórios de `n = 10.000` elementos e salva a saída completa em `docs/perfil_bruto.txt`.

## Principais funções no flat profile

| Função | Tempo próprio (s) | % do tempo total | Chamadas |
|---|---:|---:|---:|
| `bubbleSort` | 0,20 | 48,78% | 1 |
| `selectionSort` | 0,12 | 29,27% | 1 |
| `insertionSort` | 0,09 | 21,95% | 1 |
| `desceHeap` | 0,00 | 0,00% | 14.999 |
| `intercala` | 0,00 | 0,00% | 9.999 |
| `mergeSort` / `quickSort` / `heapSort` | 0,00 | 0,00% | 1 |

## Observações

Praticamente todo o tempo medido (0,41 s) ficou concentrado nos três algoritmos quadráticos, com o Bubble Sort puxando quase metade sozinho. Os algoritmos O(n log n) terminam rápido demais para `n = 10.000` e ficam abaixo da resolução de amostragem do `gprof` (0,01 s por amostra), por isso aparecem zerados mesmo tendo milhares de chamadas internas (`desceHeap` e `intercala`).

Vale notar também que o `gprof` roda sem otimização (`-O0 -pg`), então esses números servem só para ver onde o programa gasta tempo relativo, e não para comparar diretamente com os tempos do benchmark em `-O2`.
