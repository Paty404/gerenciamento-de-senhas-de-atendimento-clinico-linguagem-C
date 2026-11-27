#ifndef PAINEL_H
#define PAINEL_H

#include "atendimento.h"
#include "fila.h"

/* Exibe "<rotulo>: <codigo> (<categoria>)". */
void painel_exibir_senha(const char *rotulo, const Senha *senha);

void painel_exibir(const Filas *filas, const Atendimento *atendimento);

#endif
