#include <stdio.h>
#include <stdlib.h>
#include "matriz.h"

Matriz* criarMatriz(int linhas,int colunas){
    Matriz *m = malloc(sizeof(Matriz)); // achar uma visao para troca esse malloc 
    if(!m){
        printf("Erro falta: sem memoria. \n");
        exit(1);
    }

    m->linhas = linhas;
    m->colunas = colunas;

    m->dados = malloc(linhas * sizeof(double*)); // achar uma visao para troca esse malloc 
    if(!m->dados){
        printf("Erro: sem memoria para linhas. \n");
        exit(1);
    }

    for( int i=0;i<linhas;i++){
        m->dados[i] = calloc(colunas, sizeof(double)); // achar uma visao para troca esse calloc
        if(!m->dados[i]) {
            printf ("Erro: sem memoria para colunas. \n");
            exit(1);
        }
    }

    return m;
}

void liberarMatriz(Matriz *m) {
    if(!m) return;

    for (int i=0;i< m->linhas;i++){
        free(m->dados[i]);                   // achar uma visao para trocar o free
    }
    free(m->dados);
    free(m);
}

void imprimirMatriz(Matriz *m) {
    for(int i=0;i< m->linhas;i++){
        printf("[");
        for (int j=0; j< m->colunas;j++){
            printf("%8.2f ", m->dados[i][j]);
        }
        printf("]\n");
    }
    printf("\n");
}