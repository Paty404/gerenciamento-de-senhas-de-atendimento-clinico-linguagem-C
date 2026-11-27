#include "atendimento.h"

#include <stddef.h>

void atendimento_iniciar(Atendimento *atendimento)
{
    atendimento->em_andamento = false;
}

ResultadoChamada atendimento_registrar_chamada(Atendimento *atendimento, Filas *filas)
{
    if (atendimento->em_andamento) {
        return CHAMADA_ATENDIMENTO_EM_ANDAMENTO;
    }

    /* A senha sai da fila ao ser chamada e nunca e reinserida. */
    if (!filas_remover_proxima(filas, &atendimento->senha_atual)) {
        return CHAMADA_FILA_VAZIA;
    }

    atendimento->em_andamento = true;
    return CHAMADA_REGISTRADA;
}

const Senha *atendimento_atual(const Atendimento *atendimento)
{
    return atendimento->em_andamento ? &atendimento->senha_atual : NULL;
}

bool atendimento_finalizar(Atendimento *atendimento, Senha *finalizada)
{
    if (!atendimento->em_andamento) {
        return false;
    }

    *finalizada = atendimento->senha_atual;
    atendimento->em_andamento = false;
    return true;
}
