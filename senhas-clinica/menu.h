#ifndef MENU_H
#define MENU_H

#include "atendimento.h"
#include "fila.h"
#include "senha.h"

/* Estado completo do sistema, mantido apenas durante a execucao. */
typedef struct {
    GeradorSenhas gerador;
    Filas filas;
    Atendimento atendimento;
} Sistema;

void menu_executar(Sistema *sistema);

#endif
