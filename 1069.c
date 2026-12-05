#include <stdio.h>
#include <string.h>

int main() {
    int n;
    char linha[1005];

    if (scanf("%d", &n) != 1) {
        return 0;
    }

    while (n--) {
        scanf("%s", linha);
        int abertos = 0;
        int diamantes = 0;

        for (int i = 0; linha[i] != '\0'; i++) {
            if (linha[i] == '<') {
                abertos++;
            } else if (linha[i] == '>' && abertos > 0) {
                diamantes++;
                abertos--;
            }
        }

        printf("%d\n", diamantes);
    }

    return 0;
}
