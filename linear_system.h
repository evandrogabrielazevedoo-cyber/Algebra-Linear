#ifndef LINEAR_SYSTEM_H
#define LINEAR_SYSTEM_H

#include "matriz.h"

// Classifica o sistema em (SPD,SPI ou SI) e extrai a solução
void analisarSistemaLinear(Matriz *m);

//Verifica Injetividade , Subjetividades, Bijetividade com base no posto
void analisarFuncaoLinear(Matriz *m);

#endif