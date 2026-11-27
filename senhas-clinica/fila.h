#ifndef FILA_H
#define FILA_H

#include "senha.h"

#include <stdbool.h>
#include <stddef.h>

typedef struct No {
    Senha senha;
    struct No *proximo;
} No;

/* Fila FIFO em lista encadeada: insere no fim e remove do inicio. */
typedef struct {
    No *inicio;
    No *fim;
    size_t quantidade;
} Fila;

/* Uma fila para cada categoria, indexada pela precedencia. */
typedef struct {
    Fila por_categoria[TOTAL_CATEGORIAS];
} Filas;

void filas_iniciar(Filas *filas);
bool filas_inserir(Filas *filas, const Senha *senha);

/* Retorna a proxima senha sem remove-la, ou NULL se nao houver espera. */
const Senha *filas_consultar_proxima(const Filas *filas);

/* Atualiza a fila, retirando a proxima senha. Retorna false se vazia. */
bool filas_remover_proxima(Filas *filas, Senha *removida);

void filas_liberar(Filas *filas);

#endif
