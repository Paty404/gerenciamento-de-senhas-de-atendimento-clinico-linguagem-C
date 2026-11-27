#ifndef ENTRADA_H
#define ENTRADA_H

#include <stdbool.h>

/*
 * Leitura e validacao dos dados digitados.
 * Todas as funcoes repetem a pergunta enquanto a resposta for invalida e
 * retornam false somente se a entrada for encerrada (fim de arquivo ou erro).
 */
bool entrada_ler_inteiro(const char *mensagem, int minimo, int maximo, int *valor);
bool entrada_ler_opcao(const char *mensagem, const char *opcoes, char *escolha);
bool entrada_ler_sim_nao(const char *mensagem, bool *resposta);

#endif
