# Algoritmos de Ordenação em C

Projeto da disciplina de Algoritmos e Estrutura de Dados implementando e comparando seis algoritmos de ordenação em C (`C11`), com contagem de comparações e trocas, testes automatizados, benchmark e relatórios de qualidade.

**Integrantes:** David Vinicius Soares Lima e Anna Aires.

## Algoritmos implementados

- **Básicos (`src/basicos/`):** Bubble Sort, Selection Sort e Insertion Sort.
- **Avançados (`src/avancados/`):** Merge Sort, Quick Sort e Heap Sort.

## Estrutura do repositório

    src/
      algoritmos.h       # assinaturas das 6 funções de ordenação
      metricas.h         # struct Metricas (comparacoes e trocas)
      main.c             # executa os 6 algoritmos em um vetor de tamanho n
      bench.c            # gera o benchmark completo em formato CSV
      basicos/           # bubble.c, selection.c, insertion.c
      avancados/         # merge.c, quick.c, heap.c
    tests/
      test_basic.c       # 90 testes automatizados (casos de borda, grandes e métricas)
    docs/
      resultados.csv     # medições do benchmark (82 linhas)
      analise.md         # análise experimental dos tempos e complexidades
      cppcheck.md        # relatório da análise estática (0 avisos)
      cobertura.md       # relatório de cobertura com gcov (98,52%)
      perfil.md          # relatório de perfilamento com gprof
      uso-ia.md          # registro de uso de IA no projeto
      gcov/              # arquivos .gcov e resumo.txt

## Como compilar e usar

Compilar o programa principal (`sort_main`) com `-O2`:

    make
    ./sort_main 1000

Rodar os testes automatizados:

    make test

Rodar o benchmark e atualizar `docs/resultados.csv`:

    make bench

Rodar as ferramentas de qualidade:

    make cppcheck
    make coverage
    make profile

Limpar binários e arquivos temporários:

    make clean

## Resumo dos resultados

- **Testes:** 90/90 casos passando (`make test`).
- **Análise estática (`cppcheck`):** 0 erros e 0 avisos nos 9 arquivos.
- **Cobertura (`gcov`):** 98,52% das linhas executadas (100% em 5 algoritmos e 94,44% no Merge Sort).
- **Benchmark:** em `n = 50.000` (aleatório), os algoritmos quadráticos variaram de ~413 ms (Insertion) a ~7.420 ms (Bubble), enquanto os avançados ficaram abaixo de 4,4 ms (e abaixo de 58 ms mesmo em `n = 500.000`).
