#ifndef TREAP_H
#define TREAP_H

typedef struct No No;

// Inserir retorna 1 para sucesso, 0 para repeticao e -1 para falta de memoria.

int inserir(No **raiz, int chave, unsigned prioridade);
int remover(No **raiz, int chave);
int buscar(const No *raiz, int chave);
void mostrar(const No *raiz);
void liberar(No *raiz);

#endif
