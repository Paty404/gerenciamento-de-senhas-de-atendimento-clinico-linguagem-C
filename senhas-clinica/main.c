#include "menu.h"

int main(void)
{
    Sistema sistema;

    gerador_iniciar(&sistema.gerador);
    filas_iniciar(&sistema.filas);
    atendimento_iniciar(&sistema.atendimento);

    menu_executar(&sistema);

    filas_liberar(&sistema.filas);
    return 0;
}
