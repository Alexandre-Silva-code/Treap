#include "treap.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

int prioridade(void) {
    return rand() % 100 + 1;
}

int main(int argc, char **argv) {
    if (argc == 2 && strcmp(argv[1], "--demo") == 0) {
       srand(1);
    } else if (argc == 1) {
       srand(time(NULL));
    } else {
       return 1;
    }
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
            int ok = inserir(&raiz, x, prioridade());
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
