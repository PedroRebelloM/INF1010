#include <stdio.h>
#include <stdlib.h>

struct nodo
{
    int chave;
    int altura;
    struct nodo *esq;
    struct nodo *dir;

}; typedef struct nodo Nodo;


int extraiVetor(char * nomeArquivo, int vetor[]) {
    FILE * arquivo = fopen(nomeArquivo, "r");
    if (arquivo == NULL) {
        printf("erro ao abrir o arquivo");
        return -1;
    }
    int valor;
    int contador =0;
    while(fscanf(arquivo, "%d ", &valor) == 1) {
            vetor[contador] = valor;
            contador++;
    }
    
    fclose(arquivo);
    return contador;
}

void ordenaVetor(int vetor[], int tamanho) {
    int temporaria;
    for(int i = 0; i < tamanho-1; i++) {
        for(int j=i+1; j<tamanho; j++) {
            if(vetor[j] < vetor[i]){
                vetor[j] ^= vetor[i]; // aprendi esse swap em software basico :)
                vetor[i] ^= vetor[j];
                vetor[j] ^= vetor[i];
            }
        }
    }
}

int retornaTermoMeio(int vetor[], int *tamanho){
    int raiz = *tamanho / 2; // melhor nó será o que está ao meio do vetor ordenado
    int valorRaiz = vetor[raiz]; // salvo o valor da raiz
    // precisamos remover esse valor do vetor para nao termos valores duplicados na árvore

    for(int i = raiz; i < (*tamanho - 1); i++){ 
        vetor[i] = vetor[i+1];
    } (*tamanho)--; // reduzindo o tamanho do vetor

    return valorRaiz;
    
}

Nodo * criaNo(int valor) {
     Nodo * x = (Nodo*)malloc(sizeof(Nodo));
     x->chave = valor;
     x->altura = 0;
     x->dir = NULL;
     x->esq = NULL;
     return x;
}

Nodo * insereNo(int valor, Nodo * raiz) {
    Nodo * novoNo = criaNo(valor);
    if (raiz == NULL) {
        return novoNo;
    }

    Nodo * atual = raiz; // utilizo duas variáveis para ter o controle de quem será o nó pai e o nó filho, me permitindo conrolar
    Nodo * pai = NULL; // os próximos ramos sem perder a raiz 

    while(atual!=NULL) {
        pai = atual; // todo loop eu atualizo o no para nao perder o nó anterior ao atual

        if(valor < atual->chave){
            atual = atual->esq;  // como é uma árvore binária de busca, eu verifico os valores aqui e na linha 82 para saber se tenho que entrar no ramo 
        }                        // à esquerda ou direita

        else if(valor>atual->chave) {
            atual = atual->dir;
        }

        else {
            free(novoNo); // esse caso ocorre quando os valores são iguais, entao na teoria nao devemos inserir na árvore
            return raiz;
        }
    }
    if(valor < pai->chave){ // saindo do while eu possuo controle do nó anterior, entao só resta fazer as comparações
        pai->esq = novoNo; 
    } else {
        pai->dir = novoNo;
    }

    return raiz;

}

int atualizaAltura(Nodo * raiz) {
    if(raiz == NULL) {
        return -1;
    }

    int alturaEsq = atualizaAltura(raiz->esq);
    int alturaDir = atualizaAltura(raiz->dir);

    if(alturaDir > alturaEsq) {
        raiz->altura = alturaDir +1;
    } else {
        raiz->altura = alturaEsq + 1;
    }
    return raiz->altura;
}

void imprimePreOrdem(Nodo* raiz) {
    if(raiz!= NULL){
        printf("%d(%d)", raiz->chave, raiz->altura);
        imprimePreOrdem(raiz->esq);
        imprimePreOrdem(raiz->dir);
    }
}

void imprimeSimetrica(Nodo* raiz) {
    if(raiz!= NULL){
        imprimeSimetrica(raiz->esq);
        printf("%d(%d)", raiz->chave, raiz->altura);
        imprimeSimetrica(raiz->dir);
    }
}

void imprimePorNivel(Nodo* raiz, int tamanho) {
    if (raiz == NULL) {
        return;
    }

    Nodo* fila[tamanho]; 
    int inicio = 0; 
    int fim = 0;   

    fila[fim] = raiz;
    fim++;

    while (inicio < fim) {
        Nodo* atual = fila[inicio];
        inicio++;

        printf("%d(%d) ", atual->chave, atual->altura);

        if (atual->esq != NULL) {
            fila[fim] = atual->esq;
            fim++;
        }

        if (atual->dir != NULL) {
            fila[fim] = atual->dir;
            fim++;
        }
    }
}
int main(void){
    int vetor[100];
    int tamanhoVetor;
    Nodo * raiz = NULL;
    tamanhoVetor = extraiVetor("entrada.txt",vetor);
    if (tamanhoVetor != -1) {
            for(int i = 0; i < tamanhoVetor; i++) {
                printf("%d ", vetor[i]);
                raiz = insereNo(vetor[i], raiz);
            }
            printf("\n");
        }

    atualizaAltura(raiz);
    printf("Pré-ordem: ");
    imprimePreOrdem(raiz);
    printf("\n");

    printf("Ordem Simétrica: ");
    imprimeSimetrica(raiz);
    printf("\n");

    printf("Por nível: ");
    imprimePorNivel(raiz,tamanhoVetor);
    printf("\n");

    return 0;
}