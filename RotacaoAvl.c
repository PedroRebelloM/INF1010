#include <stdio.h>
#include <stdlib.h>

struct nodo
{
    int chave;
    int altura;
    struct nodo *esq;
    struct nodo *dir;

}; typedef struct nodo Nodo;


Nodo * rotacaoEsquerda(Nodo * no) {
    int altura = no->altura - no->dir->altura;
    Nodo * aux = no->dir;
    Nodo * aux2 = aux->esq;

    aux->esq = no;
    no->dir = aux2;

    return aux;


}

int main(void) {

}