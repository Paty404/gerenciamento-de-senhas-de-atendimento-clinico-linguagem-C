#include "menu.h"
#include "entrada.h"
#include "painel.h"

#include <stdio.h>

enum {
    OPCAO_SAIR,
    OPCAO_CADASTRAR,
    OPCAO_CONSULTAR_PROXIMA,
    OPCAO_REGISTRAR_CHAMADA,
    OPCAO_IDENTIFICAR_ATUAL,
    OPCAO_FINALIZAR,
    OPCAO_PAINEL
};

static void exibir_menu(void)
{
    printf("\n===== SENHAS DE ATENDIMENTO CLINICO =====\n");
    printf("1 - Cadastrar paciente\n");
    printf("2 - Consultar proxima senha\n");
    printf("3 - Registrar chamada\n");
    printf("4 - Identificar senha em atendimento\n");
    printf("5 - Finalizar atendimento\n");
    printf("6 - Consultar painel de chamada\n");
    printf("0 - Sair\n");
}

/* Retorna false se a entrada for encerrada durante o cadastro. */
static bool opcao_cadastrar(Sistema *sistema)
{
    Paciente paciente;
    Senha senha;

    printf("\n--- Cadastro de paciente ---\n");
    if (!paciente_cadastrar(&paciente)) {
        return false;
    }

    senha = senha_gerar(&sistema->gerador, &paciente);
    if (!filas_inserir(&sistema->filas, &senha)) {
        printf("Erro: memoria insuficiente. Paciente nao cadastrado.\n");
        return true;
    }
    senha_confirmar(&sistema->gerador, &senha);

    painel_exibir_senha("Senha emitida", &senha);
    return true;
}

static void opcao_consultar_proxima(const Sistema *sistema)
{
    const Senha *proxima = filas_consultar_proxima(&sistema->filas);

    if (proxima == NULL) {
        printf("Nao ha senhas aguardando chamada.\n");
    } else {
        painel_exibir_senha("Proxima senha", proxima);
    }
}

static void opcao_registrar_chamada(Sistema *sistema)
{
    switch (atendimento_registrar_chamada(&sistema->atendimento, &sistema->filas)) {
    case CHAMADA_REGISTRADA:
        painel_exibir_senha("Chamando senha",
                            atendimento_atual(&sistema->atendimento));
        break;
    case CHAMADA_ATENDIMENTO_EM_ANDAMENTO:
        printf("Operacao invalida: finalize o atendimento atual antes de "
               "registrar outra chamada.\n");
        break;
    case CHAMADA_FILA_VAZIA:
        printf("Nao ha senhas aguardando chamada.\n");
        break;
    }
}

static void opcao_identificar_atual(const Sistema *sistema)
{
    const Senha *atual = atendimento_atual(&sistema->atendimento);

    if (atual == NULL) {
        printf("Nao ha senha em atendimento.\n");
        return;
    }

    painel_exibir_senha("Senha em atendimento", atual);
    paciente_exibir(&atual->paciente);
}

static void opcao_finalizar(Sistema *sistema)
{
    Senha finalizada;
    const Senha *proxima;

    if (!atendimento_finalizar(&sistema->atendimento, &finalizada)) {
        printf("Operacao invalida: nao ha atendimento para finalizar.\n");
        return;
    }

    painel_exibir_senha("Atendimento finalizado", &finalizada);

    proxima = filas_consultar_proxima(&sistema->filas);
    if (proxima == NULL) {
        printf("Fila atualizada: nenhuma senha aguardando.\n");
    } else {
        painel_exibir_senha("Fila atualizada. Proxima senha", proxima);
    }
}

void menu_executar(Sistema *sistema)
{
    int opcao;
    bool continuar = true;

    while (continuar) {
        exibir_menu();
        if (!entrada_ler_inteiro("Opcao: ", OPCAO_SAIR, OPCAO_PAINEL, &opcao)) {
            break;
        }

        switch (opcao) {
        case OPCAO_CADASTRAR:
            continuar = opcao_cadastrar(sistema);
            break;
        case OPCAO_CONSULTAR_PROXIMA:
            opcao_consultar_proxima(sistema);
            break;
        case OPCAO_REGISTRAR_CHAMADA:
            opcao_registrar_chamada(sistema);
            break;
        case OPCAO_IDENTIFICAR_ATUAL:
            opcao_identificar_atual(sistema);
            break;
        case OPCAO_FINALIZAR:
            opcao_finalizar(sistema);
            break;
        case OPCAO_PAINEL:
            painel_exibir(&sistema->filas, &sistema->atendimento);
            break;
        default: /* OPCAO_SAIR */
            continuar = false;
            break;
        }
    }

    printf("\nSistema encerrado.\n");
}
