#include <stdio.h>
#include <stdlib.h>
#include "../src/algoritmos.h"

typedef void (*SortFn)(int[], int, Metricas *);

static int falhas = 0;

static int estaOrdenado(const int v[], int n) {
    for (int i = 1; i < n; i++)
        if (v[i - 1] > v[i]) return 0;
    return 1;
}

static long soma(const int v[], int n) {
    long s = 0;
    for (int i = 0; i < n; i++) s += v[i];
    return s;
}

static void verifica(const char *alg, const char *caso, SortFn fn, const int orig[], int n) {
    int *v = malloc((size_t)(n > 0 ? n : 1) * sizeof(int));
    if (v == NULL) { fprintf(stderr, "falta de memória\n"); exit(2); }
    for (int i = 0; i < n; i++) v[i] = orig[i];
    long antes = soma(v, n);
    Metricas m = {0, 0};
    fn(v, n, &m);
    int ok = estaOrdenado(v, n) && soma(v, n) == antes;
    printf("%-7s %-10s %s\n", ok ? "PASSOU" : "FALHOU", alg, caso);
    if (!ok) falhas++;
    free(v);
}
// testa vetores maiores (10000 elementos)
static void testaGrandes(const char *nome, SortFn fn) {
    int n = 10000;
    int *v = malloc(n * sizeof(int));
    if (v == NULL) {
        fprintf(stderr, "erro ao alocar memoria\n");
        exit(1);
    }

    srand(1);
    for (int i = 0; i < n; i++) {
        v[i] = rand() % 5000;
    }
    verifica(nome, "grande aleatorio", fn, v, n);

    for (int i = 0; i < n; i++) {
        v[i] = i;
    }
    verifica(nome, "grande ordenado", fn, v, n);

    for (int i = 0; i < n; i++) {
        v[i] = n - i;
    }
    verifica(nome, "grande invertido", fn, v, n);

    free(v);
}
static void testaAlgoritmo(const char *nome, SortFn fn) {
    int aleatorio[] = {5, 1, 4, 2, 8};
    int ordenado[] = {1, 2, 3, 4, 5, 6};
    int invertido[] = {6, 5, 4, 3, 2, 1};
    int duplicatas[] = {3, 1, 3, 2, 1, 3, 2};
    int negativos[] = {0, -5, 7, -1, 3};
    int unico[] = {42};
    int vazio[1] = {0};
    verifica(nome, "aleatório", fn, aleatorio, 5);
    verifica(nome, "ordenado", fn, ordenado, 6);
    verifica(nome, "invertido", fn, invertido, 6);
    verifica(nome, "duplicatas", fn, duplicatas, 7);
    verifica(nome, "negativos", fn, negativos, 5);
    verifica(nome, "n=1", fn, unico, 1);
    verifica(nome, "n=0", fn, vazio, 0);
    int dois_ord[] = {1, 2};
    int dois_inv[] = {2, 1};
    int iguais[] = {7, 7, 7, 7};

    verifica(nome, "n=2 ordenado", fn, dois_ord, 2);
    verifica(nome, "n=2 invertido", fn, dois_inv, 2);
    verifica(nome, "todos iguais", fn, iguais, 4);
    testaGrandes(nome, fn);

       
}

static void testaMetricas(const char *alg, const char *caso, SortFn fn,
                          const int orig[], int n, unsigned long comp, unsigned long mov) {
    int *v = malloc((size_t)n * sizeof(int));
    if (v == NULL) { fprintf(stderr, "falta de memória\n"); exit(2); }
    for (int i = 0; i < n; i++) v[i] = orig[i];
    Metricas m = {0, 0};
    fn(v, n, &m);
    int ok = (m.comparacoes == comp && m.trocas == mov);
    printf("%-7s %-10s métricas %s\n", ok ? "PASSOU" : "FALHOU", alg, caso);
    if (!ok) {
        printf("        esperado comp=%lu mov=%lu, obtido comp=%lu mov=%lu\n",
               comp, mov, m.comparacoes, m.trocas);
        falhas++;
    }
    free(v);
}

int main(void) {
    int base[] = {5, 1, 4, 2, 8};
    int ordenado[] = {1, 2, 3, 4, 5};

    testaAlgoritmo("bubble", bubbleSort);
    testaMetricas("bubble", "{5,1,4,2,8}", bubbleSort, base, 5, 9, 4);
    testaMetricas("bubble", "ordenado", bubbleSort, ordenado, 5, 4, 0);
    testaAlgoritmo("selection", selectionSort);
    testaMetricas("selection", "{5,1,4,2,8}", selectionSort, base, 5, 10, 2);
    testaMetricas("selection", "ordenado", selectionSort, ordenado, 5, 10, 0);
    testaAlgoritmo("merge", mergeSort);
    testaMetricas("merge", "{5,1,4,2,8}", mergeSort, base, 5, 8, 24);
    testaMetricas("merge", "ordenado", mergeSort, ordenado, 5, 7, 24);
    testaAlgoritmo("insertion", insertionSort);
    testaMetricas("insertion", "{5,1,4,2,8}", insertionSort, base, 5, 7, 4);
    testaMetricas("insertion", "ordenado", insertionSort, ordenado, 5, 4, 0);
    testaAlgoritmo("quick", quickSort);
    testaMetricas("quick", "{5,1,4,2,8}", quickSort, base, 5, 11, 2);
    testaMetricas("quick", "ordenado", quickSort, ordenado, 5, 12, 0);
    testaAlgoritmo("heap", heapSort);
    testaMetricas("heap", "{5,1,4,2,8}", heapSort, base, 5, 12, 10);
    testaMetricas("heap", "ordenado", heapSort, ordenado, 5, 12, 10);
    
    if (falhas > 0) {
        printf("\n%d teste(s) falharam\n", falhas);
        return 1;
    }
    printf("\nTodos os testes passaram\n");
    return 0;
}
