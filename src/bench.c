#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "algoritmos.h"

typedef struct {
    const char *nome;
    void (*fn)(int[], int, Metricas *);
    int avancado;
} Algoritmo;

static const Algoritmo ALGS[] = {
    {"bubble", bubbleSort, 0},
    {"selection", selectionSort, 0},
    {"insertion", insertionSort, 0},
    {"merge", mergeSort, 1},
    {"quick", quickSort, 1},
    {"heap", heapSort, 1}
};

#define NUM_ALGS (sizeof ALGS / sizeof ALGS[0])
#define REPETICOES 5

static void gerarVetor(int v[], int n, int tipo) {
    if (tipo == 0) {
        srand(42);
        for (int i = 0; i < n; i++) {
            v[i] = rand() % 1000000;
        }
    } else if (tipo == 1) {
        for (int i = 0; i < n; i++) {
            v[i] = i;
        }
    } else {
        for (int i = 0; i < n; i++) {
            v[i] = n - i;
        }
    }
}

int main(void) {
    static const int tamanhos[] = {1000, 5000, 10000, 50000, 500000};
    static const char *const tipos[] = {"aleatoria", "crescente", "decrescente"};
    int numTamanhos = (int)(sizeof tamanhos / sizeof tamanhos[0]);

    printf("algoritmo,tipo,n,tempo_ms,comparacoes,trocas\n");

    for (int i = 0; i < numTamanhos; i++) {
        int n = tamanhos[i];
        int *original = malloc((size_t)n * sizeof(int));
        int *v = malloc((size_t)n * sizeof(int));

        if (original == NULL || v == NULL) {
            fprintf(stderr, "erro ao alocar memoria para n=%d\n", n);
            free(original);
            free(v);
            return 1;
        }

        for (int t = 0; t < 3; t++) {
            gerarVetor(original, n, t);
            fprintf(stderr, "rodando n=%d (%s)...\n", n, tipos[t]);

            for (size_t k = 0; k < NUM_ALGS; k++) {
                if (n == 500000 && !ALGS[k].avancado) {
                    continue;
                }

                double tempoTotal = 0.0;
                Metricas m = {0, 0};

                for (int r = 0; r < REPETICOES; r++) {
                    memcpy(v, original, (size_t)n * sizeof(int));
                    Metricas atual = {0, 0};

                    clock_t inicio = clock();
                    ALGS[k].fn(v, n, &atual);
                    clock_t fim = clock();

                    tempoTotal += 1000.0 * (double)(fim - inicio) / CLOCKS_PER_SEC;
                    m = atual;
                }

                printf("%s,%s,%d,%.3f,%lu,%lu\n",
                       ALGS[k].nome, tipos[t], n,
                       tempoTotal / REPETICOES,
                       m.comparacoes, m.trocas);
            }
        }

        free(original);
        free(v);
    }

    return 0;
}
