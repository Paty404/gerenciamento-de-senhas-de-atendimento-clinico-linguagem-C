#include "painel.h"

#include <stdio.h>

void painel_exibir_senha(const char *rotulo, const Senha *senha)
{
    char codigo[TAMANHO_CODIGO_SENHA];

    senha_formatar(senha, codigo, sizeof codigo);
    printf("%s: %s (%s)\n", rotulo, codigo, categoria_nome(senha->categoria));
}

/* Lista todas as senhas em espera na ordem em que serao chamadas
 * caso nenhum novo paciente seja cadastrado. */
static void exibir_proximas(const Filas *filas)
{
    int categoria;
    size_t posicao = 0;

    printf("Proximas senhas aguardando chamada:\n");

    for (categoria = 0; categoria < TOTAL_CATEGORIAS; categoria++) {
        const No *no;

        for (no = filas->por_categoria[categoria].inicio; no != NULL; no = no->proximo) {
            char codigo[TAMANHO_CODIGO_SENHA];

            senha_formatar(&no->senha, codigo, sizeof codigo);
            posicao++;
            printf("  %lu. %s (%s)\n", (unsigned long)posicao, codigo,
                   categoria_nome(no->senha.categoria));
        }
    }

    if (posicao == 0) {
        printf("  Nenhuma senha aguardando.\n");
    }
}

static void exibir_quantidades(const Filas *filas)
{
    int categoria;

    printf("Pacientes em espera por categoria:\n");

    for (categoria = 0; categoria < TOTAL_CATEGORIAS; categoria++) {
        printf("  %s: %lu\n", categoria_nome((Categoria)categoria),
               (unsigned long)filas->por_categoria[categoria].quantidade);
    }
}

void painel_exibir(const Filas *filas, const Atendimento *atendimento)
{
    const Senha *atual = atendimento_atual(atendimento);

    printf("\n========== PAINEL DE CHAMADA ==========\n");
    if (atual != NULL) {
        char codigo[TAMANHO_CODIGO_SENHA];

        senha_formatar(atual, codigo, sizeof codigo);
        printf("Senha atualmente chamada: %s\n", codigo);
        printf("Categoria do atendimento: %s\n", categoria_nome(atual->categoria));
    } else {
        printf("Senha atualmente chamada: nenhuma\n");
        printf("Categoria do atendimento: -\n");
    }
    printf("---------------------------------------\n");
    exibir_proximas(filas);
    printf("---------------------------------------\n");
    exibir_quantidades(filas);
    printf("=======================================\n");
}
