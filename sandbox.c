#include <stdio.h>
#include "matriz.h"
#include "parser.h"

int main() {
    // Teste de mesa da matriz.h 

    Matriz *m1 = criarMatriz(3, 3);

    double contador = 1.0;
    for(int i=0; i< m1->linhas;i++){
        for(int j=0;j < m1->colunas;j++){
            m1->dados[i][j] = contador++;
        }
    }

    imprimirMatriz(m1);
    liberarMatriz(m1);
    
    // Teste de mesa do parser.h
    Matriz *m2 = criarMatriz(3, 3);

    char eq1[] = "2x + y = 5";
    char eq2[] = "3y - x = 4";
    char eq3[] = "y  - x = 0";

    lerEquacaoParaMatriz(eq1, m2 , 0);
    lerEquacaoParaMatriz(eq2, m2 , 1);
    lerEquacaoParaMatriz(eq3, m2 , 2);

    imprimirMatriz(m2);
    
    liberarMatriz(m2);

    return 0;
}
