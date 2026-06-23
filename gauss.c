#include <stdio.h>
#include <math.h>
#include "gauss.h"

//Usando uma margem de erro para evitar bugs de arredondamento motivo:(double quase nunca zera perfeitamente)
#define EPSILON 1e-9 // equivale a 0.0000000001

void escalonarGaussJordan(Matriz *m) {
    int r=0; // rastreor da linha pivo atual

    //Percorre colunas (esceto a ultima , e de termos independentes)
    for (int c=0 ; c < m->colunas - 1 && r < m->linhas; c++) {

        //Pivoteamento parcial:  busca a linha com o maior pivo em modulo
        int max_i = r; 
        for(int i= r + 1; i< m->linhas;i++){
            if(fabs(m->dados[i][c]) > fabs(m->dados[max_i][c])) { // fabs para calcular valor absoluto em ponto fluatuante
                max_i = i;
            }
        }

        // Ignora colunas onde o pivo e zero 
        if(fabs(m->dados[max_i][c]) < EPSILON) {
            continue;
        }

        // Troca de linhas invertendo apenas os ponteiros de lugar
        if(max_i != r){
            double *temp = m->dados[r];
            m->dados[r] = m->dados[max_i];
            m->dados[max_i]= temp;
        }
        
        //Normaliza a linha do pivo didivindo-a pelo valor do pivo
        double pivo = m->dados[r][c];
        for (int j = c; j < m->colunas;j++) {
            m->dados[r][j] /= pivo;
        }

        //Zera os elementos restantes da coluna atual (acima e abaixo do pivo)
        for(int i=0; i< m->linhas;i++) {
            if (i != r) {
                double fator = m->dados[i][c];
                for(int j= c; j < m->colunas; j++) {
                    m->dados[i][j] -= fator * m->dados[r][j];
                }
            }
        }
        r++;
    }
}

int calcularPosto(Matriz *m){
    int posto = 0;

    //contabiliza as linhas não nulas apos o escalonamento
    for(int i=0; i < m->linhas;i++){
        for(int j=0;j < m->colunas - 1;j++){
            //se encontrar coeficiente maior que a margem de erro, o posto sobe
            if(fabs(m->dados[i][j]) > EPSILON) {
                posto++;
                break;
            }
        }
    }
    
    return posto;
}
