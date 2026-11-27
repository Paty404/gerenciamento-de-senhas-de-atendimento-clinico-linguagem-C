#include "senha.h"

#include <stdio.h>

static char categoria_prefixo(Categoria categoria)
{
    switch (categoria) {
    case CATEGORIA_URGENTE:
        return 'U';
    case CATEGORIA_PREFERENCIAL:
        return 'P';
    case CATEGORIA_NORMAL:
        return 'N';
    default:
        return '?';
    }
}

const char *categoria_nome(Categoria categoria)
{
    switch (categoria) {
    case CATEGORIA_URGENTE:
        return "Urgente";
    case CATEGORIA_PREFERENCIAL:
        return "Preferencial";
    case CATEGORIA_NORMAL:
        return "Normal";
    default:
        return "Desconhecida";
    }
}

void gerador_iniciar(GeradorSenhas *gerador)
{
    int i;

    for (i = 0; i < TOTAL_CATEGORIAS; i++) {
        gerador->ultimo_numero[i] = 0;
    }
}

Senha senha_gerar(const GeradorSenhas *gerador, const Paciente *paciente)
{
    Senha senha;

    senha.paciente = *paciente;
    senha.categoria = paciente_classificar(paciente);
    senha.numero = gerador->ultimo_numero[senha.categoria] + 1;

    return senha;
}

void senha_confirmar(GeradorSenhas *gerador, const Senha *senha)
{
    gerador->ultimo_numero[senha->categoria] = senha->numero;
}

void senha_formatar(const Senha *senha, char *codigo, size_t tamanho)
{
    /* Minimo de tres digitos: 001, 002, ... */
    snprintf(codigo, tamanho, "%c%03u",
             categoria_prefixo(senha->categoria), senha->numero);
}
