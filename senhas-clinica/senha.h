#ifndef SENHA_H
#define SENHA_H

#include "paciente.h"

#include <stddef.h>

#define TAMANHO_CODIGO_SENHA 16

typedef struct {
    Categoria categoria;
    unsigned int numero;
    Paciente paciente; /* dados do paciente vinculado a senha */
} Senha;

/* Um contador independente para cada categoria. */
typedef struct {
    unsigned int ultimo_numero[TOTAL_CATEGORIAS];
} GeradorSenhas;

void gerador_iniciar(GeradorSenhas *gerador);

/* Monta a proxima senha sem consumir o numero. */
Senha senha_gerar(const GeradorSenhas *gerador, const Paciente *paciente);

/* Consome o numero; usar somente depois que a senha entrar na fila. */
void senha_confirmar(GeradorSenhas *gerador, const Senha *senha);

void senha_formatar(const Senha *senha, char *codigo, size_t tamanho);
const char *categoria_nome(Categoria categoria);

#endif
