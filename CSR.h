#ifndef CSR_H
#define CSR_H
#include "listaCompras.h"


typedef struct {
    int numLinhas;
    int numColunas;
    std::vector <float> values;
    std::vector<int> col_index;
    std::vector<int> row_ptr;
}   CSR;


CSR matrizComprasCSR(const ListaCompras& lista);

float intersecaoCSR(const CSR& matriz, int i, int j);

CSR multiplicarPorTranspostaCSR(const CSR& matriz);

CSR calcularSimilaridadeCSR(const CSR& comprasCsr);

//int clienteMaisSimilarEsparsa(const MatrizEsparsa& similaridade, int clienteIndex);

double memoriaDensa(int numLinhas, int numColunas);

double memoriaCSR(const CSR& matriz);

//void printarComparacaoEsparsa(ListaCompras *lista, char *codigos[]);


#endif