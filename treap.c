#include "treap.h"
#include <stdlib.h>
#include <stdio.h>

struct No {
    int chave;
    unsigned prioridade;
    No *esq, *dir;
};

int buscar(const No *r, int x) {
    while (r) {
        if (x == r->chave) return 1;
        r = x < r->chave ? r->esq : r->dir;
    }
    return 0;
}

// O filho esquerdo sobe e a subarvore intermediaria muda de pai
static No *girar_direita(No *r) {
    No *novo = r->esq;
    r->esq = novo->dir;
    novo->dir = r;
    return novo;
}

// O filho direito sobe e a subarvore intermediaria muda de pai
static No *girar_esquerda(No *r) {
    No *novo = r->dir;
    r->dir = novo->esq;
    novo->esq = r;
    return novo;
}

int inserir(No **raiz, int x, unsigned p) {
    No *r = *raiz;
    if (!r) {
        r = malloc(sizeof *r);
        if (!r) return -1;
        *r = (No){x, p, NULL, NULL};
        *raiz = r;
        return 1;
    }
    if (x == r->chave) return 0;
    int esquerda = x < r->chave;
    No **filho = esquerda ? &r->esq : &r->dir;
    int resultado = inserir(filho, x, p);
    // Na volta da recursao corrigimos a ordem das prioridades.
    if (resultado == 1 && (*filho)->prioridade > r->prioridade)
        *raiz = esquerda ? girar_direita(r) : girar_esquerda(r);
    return resultado;
}

int remover(No **raiz, int x) {
    No *r = *raiz;
    if (!r) return 0;
    if (x < r->chave) return remover(&r->esq, x);
    if (x > r->chave) return remover(&r->dir, x);
    if (!r->esq || !r->dir) {
        *raiz = r->esq ? r->esq : r->dir;
        free(r);
        return 1;
    }
    // Com dois filhos, promovemos o de maior prioridade
    if (r->esq->prioridade >= r->dir->prioridade) {
        *raiz = girar_direita(r);
        return remover(&(*raiz)->dir, x);
    }
    *raiz = girar_esquerda(r);
    return remover(&(*raiz)->esq, x);
}

static void imprimir(const No *r, int nivel, const char *lado) {
    if (!r) return;
    printf("%*s%s %d (%u)\n", 2*nivel, "", lado, r->chave, r->prioridade);
    imprimir(r->esq, nivel+1, "E");
    imprimir(r->dir, nivel+1, "D");
}

void mostrar(const No *r) {
    if (r) imprimir(r, 0, "Raiz");
    else puts("(vazia)");
}

void liberar(No *r) {
    if (!r) return;
    liberar(r->esq);
    liberar(r->dir);
    free(r);
}
