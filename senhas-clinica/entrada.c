#include "entrada.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAMANHO_LINHA 64

typedef enum {
    LINHA_OK,
    LINHA_INVALIDA,
    LINHA_FIM
} ResultadoLinha;

/* Le uma linha inteira e remove os espacos das extremidades. */
static ResultadoLinha ler_linha(char *destino, size_t tamanho)
{
    size_t comprimento = 0;
    size_t inicio = 0;
    bool invalida = false;
    int caractere;

    while ((caractere = getchar()) != EOF && caractere != '\n') {
        if (caractere == '\0' || comprimento + 1 >= tamanho) {
            invalida = true; /* continua lendo para descartar o restante */
        } else {
            destino[comprimento++] = (char)caractere;
        }
    }

    if (caractere == EOF && (ferror(stdin) || (comprimento == 0 && !invalida))) {
        return LINHA_FIM;
    }

    while (comprimento > 0 && isspace((unsigned char)destino[comprimento - 1])) {
        comprimento--;
    }
    destino[comprimento] = '\0';

    while (isspace((unsigned char)destino[inicio])) {
        inicio++;
    }
    memmove(destino, destino + inicio, comprimento - inicio + 1);

    return invalida ? LINHA_INVALIDA : LINHA_OK;
}

bool entrada_ler_inteiro(const char *mensagem, int minimo, int maximo, int *valor)
{
    char linha[TAMANHO_LINHA];

    for (;;) {
        ResultadoLinha resultado;
        char *fim;
        long numero;

        printf("%s", mensagem);
        fflush(stdout);

        resultado = ler_linha(linha, sizeof linha);
        if (resultado == LINHA_FIM) {
            return false;
        }

        if (resultado == LINHA_OK && linha[0] != '\0') {
            errno = 0;
            numero = strtol(linha, &fim, 10);

            if (errno == 0 && *fim == '\0' && numero >= minimo && numero <= maximo) {
                *valor = (int)numero;
                return true;
            }
        }

        printf("Entrada invalida. Digite um numero inteiro entre %d e %d.\n",
               minimo, maximo);
    }
}

bool entrada_ler_opcao(const char *mensagem, const char *opcoes, char *escolha)
{
    char linha[TAMANHO_LINHA];

    for (;;) {
        ResultadoLinha resultado;

        printf("%s", mensagem);
        fflush(stdout);

        resultado = ler_linha(linha, sizeof linha);
        if (resultado == LINHA_FIM) {
            return false;
        }

        /* A resposta deve ter exatamente um caractere. */
        if (resultado == LINHA_OK && strlen(linha) == 1) {
            char letra = (char)toupper((unsigned char)linha[0]);

            if (strchr(opcoes, letra) != NULL) {
                *escolha = letra;
                return true;
            }
        }

        printf("Entrada invalida. Digite apenas uma das letras indicadas.\n");
    }
}

bool entrada_ler_sim_nao(const char *mensagem, bool *resposta)
{
    char escolha;

    if (!entrada_ler_opcao(mensagem, "SN", &escolha)) {
        return false;
    }

    *resposta = (escolha == 'S');
    return true;
}
