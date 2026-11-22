#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No{
    char valor;
    struct No *dir;
    struct No *esq;
}No;

typedef struct No* arvore;

void RestaurarArvore(char* pre, char* in, int inicio, int fim, int* passe, arvore* r);
No* CriarNo(char c);
void POSORDER(arvore r);
void LiberarArvore(arvore *r);

int main(){
    char* arvore_pre = malloc(27*sizeof(char));
    char* arvore_in = malloc(27*sizeof(char));
    while(scanf("%s %s", arvore_pre, arvore_in) != EOF){

        int passe = 0;
        arvore r = NULL;
        RestaurarArvore(arvore_pre, arvore_in, 0, strlen(arvore_pre)-1, &passe, &r);

        POSORDER(r);
        printf("\n");
        LiberarArvore(&r);
        free(arvore_pre);
        free(arvore_in);

    }
    return 0;
}

void RestaurarArvore(char* pre, char* in, int inicio, int fim, int* passe, arvore* r){
    if(inicio > fim) return;
    int i = 0;
    while(pre[*passe] != in[i]){
        i++;
    }
    *r = CriarNo(pre[*passe]);
    (*passe)++;
    RestaurarArvore(pre, in, inicio, i-1, passe, &((*r)->esq));
    RestaurarArvore(pre, in, i+1, fim, passe, &((*r)->dir));
}

No* CriarNo(char c){
    No* novo = malloc(sizeof(No));
    novo->valor = c;
    novo->dir = NULL;
    novo->esq = NULL;
    return novo;
}

void POSORDER(arvore r){
    if(r != NULL){
        POSORDER(r->esq);
        POSORDER(r->dir);
        printf("%c", r->valor);
    }
}

void LiberarArvore(arvore *r){
    if(*r != NULL){
        LiberarArvore(&((*r)->esq));
        LiberarArvore(&((*r)->dir));
        free(*r);
    }
}
