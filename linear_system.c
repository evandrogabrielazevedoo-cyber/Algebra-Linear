#include <stdio.h>
#include <math.h>
#include "linear_system.h"
#include "gauss.h"

//Usando uma margem de erro para evitar bugs de arredondamento motivo:(double quase nunca zera perfeitamente)
#define EPSILON 1e-9 // equivale a 0.0000000001

void analisarSistemaLinear(Matriz *m){
    int posto = calcularPosto(m);
    int vars = m->colunas -1;
    int si = 0; // para marcar se o sistema e impossivel

    //Varrendo linhas procurando inconsistencias matématica
    for(int i=0; i< m->linhas;i++){
        int linha_nula = 1;

        // checa se todos os coeficiente (lado esquerdo) sao zero
        for(int j=0;j < vars; j++) {
            if (fabs(m->dados[i][j]) > EPSILON) {
                linha_nula = 0;
                break;
            }
        }

        //se o lado esquerdo zerou mas o resultado final nap (ex: 0 = 5), e impossivel
        if (linha_nula && fabs(m->dados[i][vars]) > EPSILON) {
            si = 1;
            break;
        }
    }

    printf("\n--- Analise do Sistema ---\n");

    if (si) {
        printf("Classificacao: SI (Sistema Impossivel) \n");
     } 
     else if (posto == vars) {
        printf("Classificacao: SPD (Sistema Possivel e Determinado) \n");
        printf("Solucao:\n");

        // Como Gauss-Jordan ja rodou, a resposta ja ta pronta na ultima coluna
        for(int i =0; i<vars; i++){
            printf(" x%d = %.2f\n", i+1 , m->dados[i][vars]);
        }
     }
     else {
        // Se nao e Si eo posto e menor que as variaveis , sobrou varivavel Livre
        printf("Classificacao: SPI (Sistema Possivel e Indeterminado) \n");
        printf("Variaveis livres: %d\n", vars - posto);
     }
}

// Analisa as propriedades da Transformação Linear
void analisarFuncaoLinear(Matriz *m){
    int posto = calcularPosto(m);
    int dim_dominio = m->colunas - 1;
    int dim_contradominio = m->linhas;

    printf("\n--- Propriedades da Transformação Linear ---\n");

    //Regra da Algebra
    // Injetora: posto igual a dimensao do dominio(colunas)
    // Sobrejetora: posto igual a dimensao ao contradominio (linhas)
    int injetora = (posto == dim_dominio);
    int sobrejetora = (posto == dim_contradominio);

    if(injetora){
        printf("- Injetora: Sim (Nucleo so tem o vetor nulo) \n");
    } else {
        printf("- Injetora: Não \n");
    }

    if(sobrejetora) {
        printf(" Sobrejetora: Sim (Imagem preenche o contradominio)\n");
    } else {
        printf(" Sobrejetora: Nao\n");
    }

    // Tem que ser os dois para ser bijetora
    if(injetora && sobrejetora) {
        printf ("- Bijetora: Sim\n");
    }else {
        printf ("- Bijetora: Nao\n");
    }
}