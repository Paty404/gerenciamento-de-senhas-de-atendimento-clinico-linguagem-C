#include "paciente.h"
#include "entrada.h"

#include <limits.h>
#include <stdio.h>

/* Limites das faixas etarias definidas na proposta. */
#define IDADE_LIMITE_URGENTE 80         /* urgente: idade SUPERIOR a 80 */
#define IDADE_PREFERENCIAL_FEMININO 60  /* preferencial: 60 anos ou mais */
#define IDADE_PREFERENCIAL_MASCULINO 65 /* preferencial: 65 anos ou mais */

static const char *texto_sim_nao(bool valor)
{
    return valor ? "Sim" : "Nao";
}

bool paciente_cadastrar(Paciente *paciente)
{
    Paciente novo = {GENERO_FEMININO, 0, false, false, false, false};
    char genero;

    if (!entrada_ler_opcao("Genero (F = feminino, M = masculino): ", "FM", &genero)) {
        return false;
    }
    novo.genero = (genero == 'F') ? GENERO_FEMININO : GENERO_MASCULINO;

    /* O maximo e apenas o limite do tipo int, nao uma regra do sistema. */
    if (!entrada_ler_inteiro("Idade (anos completos): ", 0, INT_MAX, &novo.idade)) {
        return false;
    }

    if (novo.genero == GENERO_FEMININO &&
        !entrada_ler_sim_nao("Esta gestante? (S/N): ", &novo.gestante)) {
        return false;
    }

    if (!entrada_ler_sim_nao("E lactante? (S/N): ", &novo.lactante) ||
        !entrada_ler_sim_nao("Apresenta necessidade especial? (S/N): ",
                             &novo.necessidade_especial) ||
        !entrada_ler_sim_nao("Possui condicao de obesidade? (S/N): ",
                             &novo.obesidade)) {
        return false;
    }

    *paciente = novo;
    return true;
}

Categoria paciente_classificar(const Paciente *paciente)
{
    bool idade_preferencial;

    /* A urgencia e testada primeiro porque tem precedencia sobre as demais. */
    if (paciente->idade > IDADE_LIMITE_URGENTE) {
        return CATEGORIA_URGENTE;
    }

    idade_preferencial =
        (paciente->genero == GENERO_FEMININO &&
         paciente->idade >= IDADE_PREFERENCIAL_FEMININO) ||
        (paciente->genero == GENERO_MASCULINO &&
         paciente->idade >= IDADE_PREFERENCIAL_MASCULINO);

    if (paciente->gestante || paciente->lactante ||
        paciente->necessidade_especial || paciente->obesidade ||
        idade_preferencial) {
        return CATEGORIA_PREFERENCIAL;
    }

    return CATEGORIA_NORMAL;
}

void paciente_exibir(const Paciente *paciente)
{
    bool feminino = (paciente->genero == GENERO_FEMININO);

    printf("Genero: %s\n", feminino ? "Feminino" : "Masculino");
    printf("Idade: %d\n", paciente->idade);
    if (feminino) {
        printf("Gestante: %s\n", texto_sim_nao(paciente->gestante));
    }
    printf("Lactante: %s\n", texto_sim_nao(paciente->lactante));
    printf("Necessidade especial: %s\n",
           texto_sim_nao(paciente->necessidade_especial));
    printf("Obesidade: %s\n", texto_sim_nao(paciente->obesidade));
}
