# Análise Experimental dos Algoritmos de Ordenação

## 1. Objetivo

Esta análise tem como objetivo avaliar o desempenho dos seis algoritmos de ordenação implementados no projeto: Bubble Sort, Selection Sort, Insertion Sort, Merge Sort, Quick Sort e Heap Sort.

A avaliação considera diferentes tamanhos de entrada e três condições dos dados: aleatórios, já ordenados e em ordem inversa. São analisados o tempo de execução, a quantidade de comparações e a quantidade de trocas ou movimentações realizadas por cada algoritmo.

## 2. Metodologia

Os experimentos foram realizados por meio do programa `bench_sort`, compilado com a opção `-O2` para habilitar otimizações do compilador.

Foram utilizados vetores com os seguintes tamanhos:

- 100 elementos;
- 1.000 elementos;
- 2.000 elementos;
- 4.000 elementos;
- 8.000 elementos.

Para cada tamanho, foram considerados três tipos de entrada:

- **Aleatória:** valores gerados com uma semente fixa (`srand(42)`), garantindo a reprodutibilidade dos dados.
- **Ordenada:** valores organizados em ordem crescente.
- **Invertida:** valores organizados em ordem decrescente.

Cada execução foi repetida cinco vezes. O tempo médio foi calculado em milissegundos, considerando apenas a execução do algoritmo, sem incluir a cópia do vetor.

Também foram registradas as quantidades de comparações e de trocas ou movimentações contabilizadas pelas métricas implementadas nos algoritmos.

## 3. Resultados experimentais

Os resultados completos das medições estão registrados no arquivo `resultados_benchmark.csv`. A tabela a seguir apresenta os tempos médios obtidos para vetores de 8.000 elementos.

### 3.1. Tempos de execução para n = 8.000

| Algoritmo | Aleatória (ms) | Ordenada (ms) | Invertida (ms) |
|---|---:|---:|---:|
| Bubble Sort | 142,574 | 0,012 | 255,774 |
| Selection Sort | 81,386 | 81,612 | 80,405 |
| Insertion Sort | 10,345 | 0,014 | 22,317 |
| Merge Sort | 0,486 | 0,156 | 0,261 |
| Quick Sort | 0,442 | 0,063 | 0,105 |
| Heap Sort | 0,717 | 0,436 | 0,605 |

### 3.2. Análise da razão T(2n)/T(n)

A razão T(2n)/T(n) permite observar como o tempo de execução varia quando o tamanho da entrada é duplicado. Para entradas aleatórias, foram obtidos os seguintes resultados:

| Algoritmo | 1.000 → 2.000 | 2.000 → 4.000 | 4.000 → 8.000 |
|---|---:|---:|---:|
| Bubble Sort | 3,86 | 4,14 | 4,04 |
| Selection Sort | 4,02 | 4,29 | 3,83 |
| Insertion Sort | 3,54 | 5,23 | 2,61 |
| Merge Sort | 2,81 | 3,47 | 1,56 |
| Quick Sort | 2,67 | 3,40 | 1,62 |
| Heap Sort | 2,22 | 3,23 | 1,85 |

Os resultados do Bubble Sort e do Selection Sort apresentam razões próximas de 4 em boa parte dos aumentos de tamanho, comportamento compatível com crescimento quadrático.

Merge Sort, Quick Sort e Heap Sort tendem a apresentar crescimento mais próximo do esperado para algoritmos de complexidade O(n log n), embora os valores medidos não sejam constantes nem reproduzam exatamente o comportamento teórico.

O Insertion Sort apresentou variações maiores entre as medições. Isso pode ocorrer devido às características dos dados e às condições de execução do experimento.

É importante considerar que tempos muito pequenos, especialmente abaixo de alguns centésimos de milissegundo, sofrem maior influência da resolução da medição e de fatores do ambiente de execução. Portanto, as razões devem ser interpretadas em conjunto com as contagens de operações e a análise teórica.

## 4. Critérios de contagem das métricas

As métricas foram contabilizadas por meio da estrutura `Metricas`, que registra o número de comparações e de trocas ou movimentações realizadas durante a execução dos algoritmos.

Os critérios utilizados apresentam algumas diferenças conforme o funcionamento de cada algoritmo:

- **Bubble Sort:** contabiliza as comparações entre elementos adjacentes e as trocas realizadas quando dois elementos estão fora de ordem.
- **Selection Sort:** contabiliza as comparações durante a busca pelo menor elemento e as trocas realizadas ao final de cada passagem, quando necessárias.
- **Insertion Sort:** contabiliza as comparações entre a chave e os elementos anteriores, além dos deslocamentos de elementos maiores para a direita. A inserção final da chave não é contabilizada como troca.
- **Merge Sort:** contabiliza as comparações entre elementos das duas partes do vetor e as movimentações para o vetor auxiliar e de volta ao vetor original.
- **Quick Sort:** contabiliza as comparações realizadas durante a partição e as trocas entre posições do vetor.
- **Heap Sort:** contabiliza as comparações realizadas na organização do heap e as trocas utilizadas para reorganizar os elementos.

Dessa forma, a métrica `trocas` não representa exatamente a mesma operação em todos os algoritmos. No Merge Sort, por exemplo, ela representa movimentações de elementos, enquanto nos demais representa principalmente trocas ou deslocamentos, conforme a implementação.

## 5. Análise estática com Cppcheck

Foi utilizada a ferramenta Cppcheck, versão 2.13.0, para analisar os arquivos da pasta `src/`, por meio da opção `--enable=all`.

A ferramenta verificou os oito arquivos analisados e identificou um aviso de estilo no arquivo `src/bench_sort.c`, relacionado ao parâmetro `argv` da função `main()`, que poderia ser declarado como constante.

Não foram apresentados erros de compilação ou outros problemas no relatório. O aviso identificado é uma recomendação de estilo e não impede o funcionamento do programa.

O resultado completo foi armazenado em `cppcheck_resultados.txt`.

## 6. Análise de cobertura com Gcov

A cobertura dos testes foi avaliada utilizando o Gcov, versão 13.3.0. Para isso, o projeto foi compilado com a opção `--coverage` e os testes automatizados foram executados.

Todos os testes dos seis algoritmos foram aprovados.

A cobertura geral das linhas de código foi de **98,52%**, considerando 135 linhas instrumentadas.

Resultados por algoritmo:

| Algoritmo | Cobertura de linhas |
|---|---:|
| Bubble Sort | 100% |
| Insertion Sort | 100% |
| Selection Sort | 100% |
| Merge Sort | 94,44% |
| Quick Sort | 100% |
| Heap Sort | 100% |

No Merge Sort, as únicas linhas não executadas foram as linhas 54 e 55, referentes ao tratamento de erro caso ocorra uma falha na alocação de memória.

Como não ocorreu falha de alocação durante os testes, esse trecho não foi executado. Portanto, a cobertura inferior a 100% está relacionada a uma condição excepcional que não foi exercitada, e não a uma falha identificada no funcionamento do algoritmo.

Os relatórios individuais foram gerados em arquivos `.gcov`.

## 7. Análise de perfilamento com Gprof

O perfilamento foi realizado utilizando o Gprof, versão 2.42. O projeto foi compilado com a opção `-pg` e executado com vetores de 8.000 elementos, contendo valores aleatórios.

O relatório identificou o tempo de execução das funções dos seis algoritmos. Os resultados do perfilamento foram:

| Algoritmo | Tempo próprio | Participação no tempo |
|---|---:|---:|
| Bubble Sort | 0,11 s | 50,00% |
| Selection Sort | 0,06 s | 27,27% |
| Insertion Sort | 0,05 s | 22,73% |
| Merge Sort | 0,00 s | 0,00% |
| Quick Sort | 0,00 s | 0,00% |
| Heap Sort | 0,00 s | 0,00% |

O Bubble Sort apresentou o maior consumo de tempo, seguido pelo Selection Sort e pelo Insertion Sort. Os algoritmos Merge Sort, Quick Sort e Heap Sort apresentaram tempos inferiores à resolução de amostragem exibida pelo Gprof, sendo registrados como 0,00 segundo.

O relatório também identificou chamadas internas das funções, como `intercala`, `ordena`, `desceHeap` e `quickSortRec`, permitindo observar a estrutura de execução dos algoritmos.

É importante destacar que o perfilamento foi realizado com a opção `-O0 -pg`, enquanto o benchmark utilizou `-O2`. Portanto, os tempos do Gprof são utilizados para identificar o consumo relativo de execução durante o perfilamento, e não para substituir os resultados do benchmark.