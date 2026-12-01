#include "listaCompras.h"
#include "similaridade.h"
#include "recomendacao.h"
#include "CSR.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {

    if (argc < 4) {
        printf("Uso:\n");
        printf("  %s 1 <arquivo.csv> <cliente1> [cliente2 ...]      (compras)\n", argv[0]);
        printf("  %s 2 <arquivo.csv> <algoritmo 0|1|2> <cliente1> [cliente2 ...]      (cliente mais similar)\n", argv[0]);
        printf("  %s 3 <arquivo.csv> <k> <algoritmo 0|1|2> <cliente1> [cliente2 ...]  (recomendacoes)\n", argv[0]);
        printf("  algoritmo: 0 = padrao, 1 = eficiente, 2 = CSR\n");
        return 1;
    }

    int escolha = atoi(argv[1]);

    ListaCompras lista;
    if (lerDados(argv[2], &lista) == 0) {
        return 1;
    }

    switch (escolha){
    case 1:
        for (int i = 3; i < argc; i++) {
            printarCompras(&lista, argv[i]);
        }
        break;

    case 2: {
        if (argc < 5) {
            printf("Uso: %s 2 <arquivo.csv> <algoritmo 0|1|2> <cliente1> [cliente2 ...]\n", argv[0]);
            return 1;
        }
        int modo = atoi(argv[3]);
        if (modo < 0 || modo > 2) {
            printf("Algoritmo invalido. Use 0, 1 ou 2.\n");
            return 1;
        }
        printarSimilaridade(&lista, &argv[4], modo);
        break;
    }

    case 3:
    if (argc < 6) {
        printf("Uso:\n");
        printf("  %s 3 <arquivo.csv> <k> <algoritmo 0|1|2> <cliente1> [cliente2 ...]  (recomendacoes: 0 padrao, 1 eficiente, 2 CSR)\n", argv[0]);

        return 1;
    } 

    int modo = atoi(argv[4]);
    if (modo < 0 || modo > 2) {
        printf("Modo invalido. Escolha 0, 1 ou 2.\n");
        return 1;
    }

    printarRecomendacoes(&lista, atoi(argv[3]), &argv[5], modo);
    break;
    }

    return 0;
}