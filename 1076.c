#include <stdio.h>
#include <stdlib.h>

typedef struct No{
    int valor; 
    struct No* prox;
}No;

typedef struct Pilha{
    No* topo;
}Pilha;

typedef struct Grafo{
    int num_vertices;
    No** Adjacentes;
}Grafo;

No* CriarNo(int valor);
Grafo* CriarGrafo(int num_vert);
void AdicionarLista(No** lista, int valor);
void Push(Pilha* p, int valor);
int Pop(Pilha* p);
int PilhaVazia(Pilha * p);
void LiberarPilha(Pilha *p);
void LiberarGrafo(Grafo* g);
void LiberarLista(No** lista);
Pilha* InitPilha();
int num_passos(Grafo* g, int* visitado, int comeco);

int main(){
    int instancias = 0;
    scanf("%d", &instancias);
    for(int i = 0; i < instancias; i++){
        //Declaração e criação do grafo
        int num_vert, num_arestas, comeco;
        scanf(" %d", &comeco);
        scanf(" %d %d", &num_vert, &num_arestas);
        Grafo *g = CriarGrafo(num_vert);
        for(int j = 0; j < num_arestas; j++){
            int no1, no2;
            scanf(" %d %d", &no1, &no2);
            AdicionarLista(&(g->Adjacentes[no1]), no2);
            AdicionarLista(&(g->Adjacentes[no2]), no1);
        }
        //Descobrir o minimo de operações
        //Vetor que verifica se já segui o caminho
        int visitado[num_vert];
        for(int k = 0; k < num_vert; k++) visitado[k] = 0;
        printf("%d\n", num_passos(g, visitado, comeco));
        LiberarGrafo(g);
    }
    return 0;
}

No* CriarNo(int valor){
    No* novo = malloc(sizeof(No));
    novo->valor = valor;
    novo->prox = NULL;
    return novo;
}

Grafo* CriarGrafo(int num_vert){
    Grafo* g = malloc(sizeof(Grafo));
    g->num_vertices = num_vert;
    g->Adjacentes = calloc(g->num_vertices, sizeof(No*));
    return g;
}

void AdicionarLista(No** lista, int valor){
    No* novo = CriarNo(valor);
    novo->prox = *lista;
    *lista = novo;
}

void Push(Pilha* p, int valor){
    No* novo = malloc(sizeof(No));
    novo->valor = valor;
    novo->prox = p->topo;
    p->topo = novo;
}

int Pop(Pilha* p){
    if(PilhaVazia(p)) return -1;
    else{
        No* temp = p->topo;
        int t = p->topo->valor;
        p->topo = p->topo->prox;
        free(temp);
        return t;
    }
}

int PilhaVazia(Pilha * p){
    if(p->topo == NULL) return 1;
    else return 0;
}

void LiberarPilha(Pilha *p){
    while(!PilhaVazia(p)){
        No* temp = p->topo;
        p->topo = p->topo->prox;
        free(temp);
    }
    free(p);
}

void LiberarGrafo(Grafo* g){
    for(int i = 0; i < g->num_vertices; i++){
        LiberarLista(&(g->Adjacentes[i]));
    }
    free(g->Adjacentes);
    free(g);
}

void LiberarLista(No** lista){
    if(*lista == NULL) return;
    else{
        No* temp = (*lista);
        (*lista) = (*lista)->prox;
        free(temp);
        LiberarLista(lista);
    }
}

Pilha* InitPilha(){
    Pilha* p = malloc(sizeof(Pilha));
    p->topo = NULL;
    return p;
}


int num_passos(Grafo* g, int* visitado, int comeco){
    Pilha* p = InitPilha();
    int acoes = 0;
    Push(p,comeco);
        visitado[comeco] = 1;
    while(!PilhaVazia(p)){
        No* aux = g->Adjacentes[p->topo->valor];
        while(aux != NULL && visitado[aux->valor]) aux = aux->prox;

        if(aux != NULL){
            visitado[aux->valor] = 1;
            Push(p, aux->valor);
            acoes++;
        }
        else{
            Pop(p);
            if(!PilhaVazia(p)){
                acoes++;
            }
        }
    }
    LiberarPilha(p);
    return acoes;
}
