#include <stdio.h>
#include <stdlib.h>

struct nodo
{
    int chave;
    int altura;
    struct nodo *esq;
    struct nodo *direita;

}; typedef struct nodo Nodo;


int extraiVetor(char * nomeArquivo, int vetor[100]) {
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

void ordenaVetor(int vetor[100], int tamanho) {
    int temporaria;
    for(int i = 0; i <= tamanho; i++) {
        for(int j=i+1; j<tamanho; j++) {
            if(vetor[j] < vetor[i]){
                vetor[j] ^= vetor[i]; // aprendi esse swap em software basico :)
                vetor[i] ^= vetor[j];
                vetor[j] ^= vetor[i];
            }
        }
    }
}

int *popularArvore(int vetor[100]) {
    if(vetor == NULL) {
        return -1;
    }

    Nodo *no = (Nodo*)malloc(sizeof(Nodo));

}

int main(void){
    int vetor[100];
    int tamanhoVetor;
    tamanhoVetor = extraiVetor("entrada.txt",vetor);
    ordenaVetor(vetor, tamanhoVetor);
    if (tamanhoVetor != -1) {
            for(int i = 0; i < tamanhoVetor; i++) {
                printf("%d ", vetor[i]);
            }
            printf("\n");
        }
}