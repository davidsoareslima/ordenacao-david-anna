
#include "../algoritmos.h"

static void quickSortRec(int v[], int inicio, int fim, Metricas *m) {
    int i = inicio;
    int j = fim;
    // pivo no meio para evitar pior caso O(n^2) em vetores ja ordenados ou invertidos
    int pivo = v[inicio + (fim - inicio) / 2];
    while (i <= j) {
        while (1) {
            m->comparacoes++;
            if (v[i] < pivo) {
                i++;
            } else {
                break;
            }
        }

        while (1) {
            m->comparacoes++;
            if (v[j] > pivo) {
                j--;
            } else {
                break;
            }
        }

        if (i <= j) {
            if (i < j) {
                int temp = v[i];
                v[i] = v[j];
                v[j] = temp;
                m->trocas++;
            }

            i++;
            j--;
        }
    }

    if (inicio < j) {
        quickSortRec(v, inicio, j, m);
    }

    if (i < fim) {
        quickSortRec(v, i, fim, m);
    }
}

void quickSort(int v[], int n, Metricas *m) {
    if (n > 1) {
        quickSortRec(v, 0, n - 1, m);
    }
}
