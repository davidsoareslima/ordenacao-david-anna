
#include "../algoritmos.h"

static void desceHeap(int v[], int n, int i, Metricas *m) {
    int maior = i;
    int esquerda = 2 * i + 1;
    int direita = 2 * i + 2;

    if (esquerda < n) {
        m->comparacoes++;
        if (v[esquerda] > v[maior]) {
            maior = esquerda;
        }
    }

    if (direita < n) {
        m->comparacoes++;
        if (v[direita] > v[maior]) {
            maior = direita;
        }
    }

    if (maior != i) {
        int temp = v[i];
        v[i] = v[maior];
        v[maior] = temp;
        m->trocas++;

        desceHeap(v, n, maior, m);
    }
}

void heapSort(int v[], int n, Metricas *m) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        desceHeap(v, n, i, m);
    }

    for (int i = n - 1; i > 0; i--) {
        int temp = v[0];
        v[0] = v[i];
        v[i] = temp;
        m->trocas++;

        desceHeap(v, i, 0, m);
    }
}
