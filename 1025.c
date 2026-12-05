#include <stdio.h>
#include <stdlib.h>

int comparar(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

int busca_binaria(int arr[], int n, int alvo) {
    int esq = 0, dir = n - 1, res = -1;
    while (esq <= dir) {
        int meio = esq + (dir - esq) / 2;
        if (arr[meio] == alvo) {
            res = meio;
            dir = meio - 1;
        } else if (arr[meio] < alvo) {
            esq = meio + 1;
        } else {
            dir = meio - 1;
        }
    }
    return res;
}

int main() {
    int n, q, caso = 1;
    int marmores[10005];

    while (scanf("%d %d", &n, &q) == 2 && (n != 0 || q != 0)) {
        for (int i = 0; i < n; i++) {
            scanf("%d", &marmores[i]);
        }

        qsort(marmores, n, sizeof(int), comparar);

        printf("CASE# %d:\n", caso++);

        for (int i = 0; i < q; i++) {
            int consulta;
            scanf("%d", &consulta);

            int pos = busca_binaria(marmores, n, consulta);
            if (pos != -1) {
                printf("%d found at %d\n", consulta, pos + 1);
            } else {
                printf("%d not found\n", consulta);
            }
        }
    }

    return 0;
}
