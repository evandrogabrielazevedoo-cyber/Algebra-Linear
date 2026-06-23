#include <stdio.h>
#include <math.h>
#include "vector_space.h"
#include "gauss.h"

//Usando uma margem de erro para evitar bugs de arredondamento motivo:(double quase nunca zera perfeitamente)
#define EPSILON 1e-9 // equivale a 0.0000000001

void encontrarBaseImagem(Matriz *m) {
    int vars= m->colunas -1;
    int linha_atual = 0;

    printf("\n--- Base da Imagem (Espaco Coluna) ---\n");
    printf("Colunas originais com pivo:\n");

    // Varre a digaonal procurando os pivos (no caso os 1)
    for(int c=0;c <vars;c++) {
        if(linha_atual < m->linhas && fabs(m->dados[linha_atual][c] - 1.0) < EPSILON){
            printf("- Coluna %d\n", c+1);
            linha_atual++;
        }
    }
}

void encontrarBaseNucleo(Matriz *m) {
    int vars= m->colunas - 1;
    int posto= calcularPosto(m);

    printf("\n--- Base Nucleo ---\n");

    //Se bateu com o numero de vars, nao tem variavel livre
    if(posto == vars) {
        printf("Dimensao: 0\n");
        printf ("Nucleo: {0} (so o vetor nulo)\n");
        return;
    }

    int nulidade = vars - posto;
    printf("Dimensao: %d\n", nulidade);
    printf("Vetores do Nucleo:\n");

    //Array pra marcar a linha de cada pivo (-1 = variavel livre)
    int pivos[vars];
    for (int i = 0; i< vars;i++) pivos[i] = -1;  // limpando para garantir que nao haja lixo

    int l =0;
    for (int c=0; c < vars;c++) {
        if(l < m->linhas && fabs(m->dados[l][c] - 1.0 ) < EPSILON) {
            pivos[c] = l ; // guarda a linha do pivo
            l++;
        }
    }

    // Gera um vetor do nucleo pra cada variavel livre
    int v_idx= 1;
    for(int c =0; c < vars; c++) {
        if(pivos[c] == -1) { //Achou variavel livre
            printf(" v%d = [ ", v_idx++);    

            for(int i=0; i < vars; i++){
                if(i==c) {
                    // A propria variavel livre ganha 1
                    printf(" 1.00 ");
                } else if (pivos[i] != -1) {
                    //Joga a variavel dependente pro outro lado  (inverte sinal)
                    int linha_pivo = pivos[i];
                    printf("%5.2f ", - m->dados[linha_pivo][c]);
                }else {
                    // Outras variaveis livres zeram
                    printf(" 0.00 ");
                }
            }
            printf(" ]\n");
        }
    }
}
