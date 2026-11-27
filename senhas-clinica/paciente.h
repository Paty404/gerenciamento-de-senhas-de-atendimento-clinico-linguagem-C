#ifndef PACIENTE_H
#define PACIENTE_H

#include <stdbool.h>

typedef enum {
    GENERO_FEMININO,
    GENERO_MASCULINO
} Genero;

/* A ordem dos valores representa a precedencia: o menor e chamado primeiro. */
typedef enum {
    CATEGORIA_URGENTE,
    CATEGORIA_PREFERENCIAL,
    CATEGORIA_NORMAL,
    TOTAL_CATEGORIAS
} Categoria;

typedef struct {
    Genero genero;
    int idade;
    bool gestante;
    bool lactante;
    bool necessidade_especial;
    bool obesidade;
} Paciente;

/* Retorna false se a entrada for encerrada antes do fim do cadastro. */
bool paciente_cadastrar(Paciente *paciente);
Categoria paciente_classificar(const Paciente *paciente);
void paciente_exibir(const Paciente *paciente);

#endif
