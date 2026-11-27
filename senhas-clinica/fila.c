#include "fila.h"

#include <stdlib.h>

void filas_iniciar(Filas *filas)
{
    int i;

    for (i = 0; i < TOTAL_CATEGORIAS; i++) {
        filas->por_categoria[i].inicio = NULL;
        filas->por_categoria[i].fim = NULL;
        filas->por_categoria[i].quantidade = 0;
    }
}

bool filas_inserir(Filas *filas, const Senha *senha)
{
    Fila *fila = &filas->por_categoria[senha->categoria];
    No *novo = malloc(sizeof *novo);

    if (novo == NULL) {
        return false;
    }

    novo->senha = *senha;
    novo->proximo = NULL;

    if (fila->fim == NULL) {
        fila->inicio = novo;
    } else {
        fila->fim->proximo = novo;
    }
    fila->fim = novo;
    fila->quantidade++;

    return true;
}

const Senha *filas_consultar_proxima(const Filas *filas)
{
    int i;

    /* Percorre na ordem Urgente, Preferencial e Normal. */
    for (i = 0; i < TOTAL_CATEGORIAS; i++) {
        if (filas->por_categoria[i].inicio != NULL) {
            return &filas->por_categoria[i].inicio->senha;
        }
    }

    return NULL;
}

bool filas_remover_proxima(Filas *filas, Senha *removida)
{
    const Senha *proxima = filas_consultar_proxima(filas);
    Fila *fila;
    No *primeiro;

    if (proxima == NULL) {
        return false;
    }

    fila = &filas->por_categoria[proxima->categoria];
    primeiro = fila->inicio;
    *removida = primeiro->senha;

    fila->inicio = primeiro->proximo;
    if (fila->inicio == NULL) {
        fila->fim = NULL;
    }
    fila->quantidade--;
    free(primeiro);

    return true;
}

void filas_liberar(Filas *filas)
{
    Senha descartada;

    while (filas_remover_proxima(filas, &descartada)) {
        /* cada chamada libera um no */
    }
}
