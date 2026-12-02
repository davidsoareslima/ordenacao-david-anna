
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "algoritmos.h"

typedef struct {
    const char *nome;
    void (*fn)(int[], int, Metricas *);
} Algoritmo;

static const Algoritmo ALGS[] = {
    {"bubble", bubbleSort},
    {"selection", selectionSort},
    {"insertion", insertionSort},
    {"merge", mergeSort},
    {"quick", quickSort},
    {"heap", heapSort}
};

#define NUM_ALGS (sizeof ALGS / sizeof ALGS[0])

#define REPETICOES 5

static void gerarVetor(int v[], int n, const char *tipo) {
    for (int i = 0; i < n; i++) {
        if (strcmp(tipo, "aleatoria") == 0) {
            v[i] = rand() % 1000000;
        } else if (strcmp(tipo, "ordenada") == 0) {
            v[i] = i;
        } else {
            v[i] = n - i;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Uso: %s <tamanho>\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);

    if (n <= 0) {
        printf("O tamanho deve ser positivo.\n");
        return 1;
    }

    int *original = malloc((size_t)n * sizeof(int));
    int *v = malloc((size_t)n * sizeof(int));

    if (original == NULL || v == NULL) {
        printf("Erro ao alocar memoria.\n");
        free(original);
        free(v);
        return 1;
    }

    srand(42);

    const char *tipos[] = {"aleatoria", "ordenada", "invertida"};

    printf("algoritmo,tipo,n,tempo_ms,comparacoes,trocas\n");

    for (int t = 0; t < 3; t++) {
        gerarVetor(original, n, tipos[t]);

        for (size_t k = 0; k < NUM_ALGS; k++) {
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

            double tempoMedio = tempoTotal / REPETICOES;

            printf("%s,%s,%d,%.3f,%lu,%lu\n",
                   ALGS[k].nome, tipos[t], n, tempoMedio,
                   m.comparacoes, m.trocas);
        }
    }

    free(original);
    free(v);

    return 0;
}
