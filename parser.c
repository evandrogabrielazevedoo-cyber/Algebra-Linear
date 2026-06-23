#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"
#include "matriz.h"

int coluna_var(char c){
    switch (c){                            //pensar em substituir isso por struct ou funçao
        case 'x': case 'X': return 0;
        case 'y': case 'Y': return 1;
        case 'z': case 'Z': return 2;
        case 't': case 'T': return 3;
        default: return -1;
    }
}

void lerEquacaoParaMatriz(char *equacao, Matriz *m, int linha) {
    int i= 0, sinal = 1 , tem_num = 0 , lado_dir = 0;
    double val = 0.0;
    int tam = strlen(equacao);

    while (i< tam) {
        char c = equacao[i];

        if (c == ' '){
            i++;
            continue;
        }

        if (c == '='){
            lado_dir = 1;
            sinal = 1;
            i++;
            continue;
        }

        if (c == '+'){
            sinal = 1;
            i++;
            continue;
        }

        if (c == '-'){
            sinal = -1;
            i++;
            continue;
        }

        if((c >= '0' && c <= '9') || c == '.') {
            char buf[32];
            int b_idx = 0;

            while (i< tam && ((equacao[i] >= '0' && equacao[i] <= '9') || equacao[i] == '.')) {
                buf[b_idx++] = equacao[i++];
            }
            buf[b_idx] = '\0'; //  melhorar essa parte

            val = atof(buf); // converte de string para double
            tem_num = 1;
            continue;
        }

        if ((( c >= 'a' && c <='z') || (c>= 'A' && c<= 'Z')) && !lado_dir) {
            if (!tem_num) val = 1.0;

            int col = coluna_var(c);
            if(col != -1 && col < (m->colunas -1)) {
                m->dados[linha][col] = val * sinal;
            }

            tem_num = 0;
            val = 0.0;
            sinal = 1;
            i++;
            continue;
        }

        i++;

    }
    if (lado_dir && tem_num) {
        m->dados[linha][m->colunas - 1] = val* sinal;
    }
}