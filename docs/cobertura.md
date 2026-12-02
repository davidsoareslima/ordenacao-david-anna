# Cobertura de Testes (gcov)

A cobertura foi medida rodando `make coverage`, que compila os testes com `-O0 -g --coverage`, executa os 90 casos de `tests/test_basic.c` e gera o resumo em `docs/gcov/resumo.txt` junto com os arquivos `.gcov` de cada algoritmo.

## Resultado por algoritmo

| Algoritmo | Linhas executadas | Cobertura |
|---|---:|---:|
| Bubble Sort | 14 / 14 | 100,00% |
| Selection Sort | 13 / 13 | 100,00% |
| Insertion Sort | 13 / 13 | 100,00% |
| Merge Sort | 34 / 36 | 94,44% |
| Quick Sort | 30 / 30 | 100,00% |
| Heap Sort | 29 / 29 | 100,00% |
| **Total** | **133 / 135** | **98,52%** |

## O que ficou sem cobrir

Cinco dos seis algoritmos atingiram 100% das linhas e branches. Apenas o `merge.c` ficou em 94,44% porque 2 linhas não foram executadas: o `if (aux == NULL)` que trata falha de alocação do `malloc`. Como nenhum teste falha na alocação de memória, esse desvio não chega a ser acionado.
