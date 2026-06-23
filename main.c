#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "matriz.h"
#include "parser.h"
#include "gauss.h"
#include "linear_system.h"
#include "vector_space.h"

void lerDoArquivo(Matriz *sistema) {
    printf("\n[*] Buscando arquivo 'sistema_teste.txt' ... \n");  // fazer depois pra qualquer nome de arquivo
    FILE *f = fopen ("sistema_teste.txt", "r");

    if (!f) {
        printf("\n[!] Erro: Arquivo nao encontrado na pasta. \n");
        exit(1);
    }

    char linha[256];
    int i=0;

    printf("[+] Arquivo encontrado! Lendo equacoes: \n\n");
    while (fgets(linha,sizeof(linha), f) && i < sistema->linhas) {
        linha[strcspn(linha, "\n")] = 0;
        printf("\tEq %d: %s\n", i+ 1, linha);
        lerEquacaoParaMatriz(linha,sistema,i);
        i++;
    }
    fclose(f);
}

void lerDoTerminal(Matriz *sistema) {
    char linha[256];
    printf("\n[*] Digite as %d equacoes do sistema: \n\n", sistema->linhas);

    for(int i=0; i< sistema->linhas;i++){
        printf("\tEq %d: ", i + 1);
        fgets(linha, sizeof(linha), stdin);
        linha[strcspn(linha, "\n")] = 0;
        lerEquacaoParaMatriz(linha,sistema, i);
    }
}

int main() {
    printf("==================================================\n");
    printf("            SISTEMA DE ALGEBRA LINEAR EM C        \n");
    printf("==================================================\n\n");

    Matriz *sistema = criarMatriz (4, 5);  //fazer depois para poder escolher o tamanho da matriz

    printf("Como deseja inserir as Equações?\n");
    printf("\t[1] Ler do Arquivo 'sistema_teste.txt'\n");
    printf("\t[2] Digitar Manualmente no terminal\n");
    printf("Digite a Opcao: ");

    char entrada[10];
    fgets(entrada, sizeof(entrada), stdin);
    int opcao = atoi(entrada);

    if (opcao == 1) {
        lerDoArquivo(sistema);
    }else if (opcao == 2) {
        lerDoTerminal(sistema);
    } else {
        printf ("\n Erro: Opcao Invalida. \n");
        liberarMatriz(sistema);
        return 1;
    }

    printf("\n[* Traduzindo o sistema para Matriz Aumentada \n]");
    printf("\n --- Matriz Resultante [ A | b] ---\n");
    imprimirMatriz(sistema);

    printf("\n[*] Aplicando Eliminação de Gauss-Jordan \n");
    escalonarGaussJordan(sistema);
    printf("\n--- Matriz Escalonada Reduzida --- \n");
    imprimirMatriz(sistema);

    int posto = calcularPosto(sistema);
    printf("\n[+] Posto da matriz (linhas não nulas): %d\n", posto);

    analisarSistemaLinear(sistema);
    analisarFuncaoLinear(sistema);

    encontrarBaseImagem(sistema);
    encontrarBaseNucleo(sistema);

    liberarMatriz(sistema);
    printf("\n[+] Operacao concluida com sucesso! \n ");

    return 0;
}

// trocar -> por .
// trocar malloc , calloc , free
// trocar o ponteiro de ponteiro ex : **m
// ver se há realmente necessidade do #ifndef e #endif
//fabs 
//atoi e atoff
//achar onde ta o typedef do equacao
//strlen