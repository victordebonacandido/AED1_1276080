#include <stdio.h>
#include <stdlib.h>
#define INF 100000

int** RetornaMatriz(int num_vert);
void LiberarMatriz(int** matriz, int num_vert);
int* CriaVetor(int num);
int** InserirGrafo(int** matriz, int partida, int destino, int peso);
int Djkastra(int** grafo, int visitado[], int V, int E, int distancia[], int comeco);

int main(){
    int num_nos, num_vert, nos_caminho, no_reparo;
    while(scanf("%d %d %d %d", &num_nos, &num_vert, &nos_caminho, &no_reparo) == 4 && num_nos != 0){
        int** grafo = RetornaMatriz(num_nos);
            for(int i = 0; i < num_vert; i++){
                int partida, destino, peso;
                scanf(" %d %d %d", &partida, &destino, &peso);
                InserirGrafo(grafo, partida, destino, peso);
            }
        int* visitado = CriaVetor(num_nos);
        int* distancia = CriaVetor(num_nos);
        int resposta = Djkastra(grafo, visitado, num_nos, nos_caminho, distancia, no_reparo);
        printf("%d\n", resposta);
        LiberarMatriz(grafo, num_nos);
        free(visitado);
        free(distancia);
    }
    return 0;
}

int Djkastra(int** grafo, int visitado[], int V, int E, int distancia[], int comeco){
    for(int i = 0; i < V; i++){
        distancia[i] = INF;
        visitado[i] = 0;
    }
    distancia[comeco] = 0;
    for(int i = 0; i < V; i++){
        int u = -1;
        int menor_dist = INF;

        for(int j = 0; j < V; j++){
            if(!visitado[j] && distancia[j] < menor_dist){
                menor_dist = distancia[j];
                u = j;  
            }
        }
        if(u == -1 || u == E - 1) break;

        visitado[u] = 1;

        for(int v = 0; v < V; v++){
            if(u < E && v != u+1) continue;
            if(!visitado[v] && grafo[u][v] != INF && distancia[u] + grafo[u][v] < distancia[v]){
                distancia[v] = distancia[u] + grafo[u][v];
            }
        }
    }
    return distancia[E-1];
}

int** RetornaMatriz(int num_vert){
    int** Matriz = malloc(num_vert*sizeof(int*));
    for(int i = 0; i < num_vert; i++){
        Matriz[i] = malloc(num_vert*sizeof(int));
    }

    for(int k = 0; k < num_vert; k++){
        for(int j = 0; j < num_vert; j++){
            if(k == j) Matriz[k][j] = 0;
            else Matriz[k][j] = INF;
        }
    }
    return Matriz;
}

void LiberarMatriz(int** matriz, int num_vert){
    for(int i = 0; i < num_vert; i++){
        free(matriz[i]);
    }
    free(matriz);
}

int* CriaVetor(int num){
    int* novo = malloc(num*sizeof(int));
    for(int i = 0; i < num; i++){
        novo[i] = 0;
    }
    return novo;
}



int** InserirGrafo(int** matriz, int partida, int destino, int peso){
    matriz[partida][destino] = peso;
    matriz[destino][partida] = peso;
    return matriz;
}
