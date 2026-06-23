
#ifndef MATRIZ_H
#define MATRIZ_H

//estrutural principal da matriz

typedef struct{
    int linhas;
    int colunas;
    double **dados;  // ponteiro duplo para ocorrer alocação dinamica(recursividade) trocar essa parte por laço de repetição
} Matriz ;

// Funções 

Matriz* criarMatriz(int linhas, int colunas);
void liberarMatriz(Matriz *m);
void imprimirMatriz (Matriz *m);

#endif