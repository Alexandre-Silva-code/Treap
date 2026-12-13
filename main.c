#include "treap.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdint.h>

// Gerador congruencial de 32 bits para repetir a demonstracao.
static unsigned prioridade(uint32_t *estado) {
    *estado = (uint32_t)(1664525UL * *estado + 1013904223UL);
    return *estado >> 16;
}

int main(int argc, char **argv) {
    uint32_t estado = (uint32_t)time(NULL);
    if (argc == 2 && strcmp(argv[1], "--demo") == 0) estado = 1;
    else if (argc != 1) return 1;
    No *raiz = NULL;
    char linha[128], op, extra;
    int x;
    while (fgets(linha, sizeof linha, stdin)) {
        int n = sscanf(linha, " %c %d %c", &op, &x, &extra);
        if (n == 1 && op == 's') break;
        if (n != 2 || !strchr("ibr", op)) {
            puts("Use i, b ou r com uma chave, ou s para sair.");
            continue;
        }
        if (op == 'i') {
            int ok = inserir(&raiz, x, prioridade(&estado));
            puts(ok == 1 ? "Inserida" : ok == 0 ? "Repetida" : "Sem memoria");
        } else if (op == 'b') {
            puts(buscar(raiz, x) ? "Encontrada" : "Ausente");
        } else {
            puts(remover(&raiz, x) ? "Removida" : "Ausente");
        }
        mostrar(raiz);
    }
    liberar(raiz);
    return 0;
}
