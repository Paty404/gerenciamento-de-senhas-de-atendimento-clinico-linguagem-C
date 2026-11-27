#ifndef ATENDIMENTO_H
#define ATENDIMENTO_H

#include "fila.h"

#include <stdbool.h>

typedef struct {
    bool em_andamento;
    Senha senha_atual; /* valida somente se em_andamento for true */
} Atendimento;

typedef enum {
    CHAMADA_REGISTRADA,
    CHAMADA_ATENDIMENTO_EM_ANDAMENTO,
    CHAMADA_FILA_VAZIA
} ResultadoChamada;

void atendimento_iniciar(Atendimento *atendimento);
ResultadoChamada atendimento_registrar_chamada(Atendimento *atendimento, Filas *filas);

/* Retorna a senha em atendimento, ou NULL se nao houver. */
const Senha *atendimento_atual(const Atendimento *atendimento);

/* Retorna false se nao houver atendimento a finalizar. */
bool atendimento_finalizar(Atendimento *atendimento, Senha *finalizada);

#endif
