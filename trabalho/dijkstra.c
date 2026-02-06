#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

struct Nodo{
    int id;
    double dist;
    struct Nodo* next;
};

typedef struct Nodo ArestaLista;

typedef struct {
    int id;
    double x, y;
    int quantidade;
    int verificação; //pra ver se já foi explorado
    ArestaLista* head;
}Vertices;

typedef struct{
    NodeFila* n;//mudar pra lista ligada
    int tamanho;
}Fila;

typedef struct{
    int o, d, peso;
    NodeFila* next;
}NodeFila;

int main(){
    Vertices vetorV[10];
    Fila fila;
    int resultados[10];

    int origemP, destinoF;

    return 0;
}

Vertices criaV() {
    Vertices* v = (Vertices *)malloc( sizeof(Vertices) );
    v->head= criaL();
}

ArestaLista* criaL(){
    ArestaLista* a = (ArestaLista *)malloc( sizeof(ArestaLista) );
    a->dist = 0;
    a->id = 0;
    a->next = NULL;

    return a;
}

void dijkstra( int origem, int destino, Vertices* vertice[10], Fila* fila, int* resultados, int dist ){ //o destino vai seguir o msm até o final da execução
    ArestaLista* puppet = vertice[origem]->head;
    vertice[origem]->verificação = 1;

    while( puppet != NULL ) {
        inserirFila( fila, puppet->dist + dist, puppet->id );
        puppet = puppet->next;
    }

    if ( fila->n->d != origem ) {
        do{
            inserirResultados( resultados, fila->n->d, fila->n->peso );
            removerPFila(fila);
            if ( fila->n->d == destino ) {
                return;
            }
        }while( vertice[fila->n->d]->verificacao != 1 );
        
    }

    dijkstra( fila->n->o, destino, vertice, fila, resultados, fila->n->peso );
}

void inserirResultados( int* vetor, int destino, int peso ){
    if( vetor[destino] < peso || !vetor[destino] ) {
        vetor[destino] = peso;
    }
    return;
}

/*
    Fazer um vetor pra guardar os resultados, vertice anterior e peso, o da origem primaria vei ser 0
    Pegar o id da origem(origem primaria) e colocar na hash pra ver onde ta no vetor de vértices
    Pegar as arestas de toda a origem e colocar na fila, guardar a origem primária
    Colocar o com o menor peso no vetor e marcar o vértice como explorado e passar para as arestas dele
    Repetir o processo até o que estar em primerio na fila seja o destino final
*/

// Inicializar resultados[10] com INFINITY (da math.h)
// resultados[origem] = 0;
