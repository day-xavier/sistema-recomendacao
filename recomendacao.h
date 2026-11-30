#ifndef RECOMENDACAO_H
#define RECOMENDACAO_H

#include <vector>
#include "similaridade.h"
#include "listaCompras.h"
#include "CSR.h"

enum Modo { PADRAO, EFICIENTE, ESPARSA };

typedef struct {
    int produto; 
    float rank;
} Ranking;

int *analogos(float **matrizSimilaridade, int clientes, int indiceCliente, int *numAnalogos);
int *jaAdquiridos(ListaCompras *lista, int indiceCliente);

Ranking *criarRank(int numProd);
void atualizarRank(ListaCompras *lista, float **matrizSimilaridade, int indiceCliente, int *vetorAnalogos, int numAnalogos, int *vetorAdquiridos, Ranking *rank);
std::vector<int> melhoresCandidatos(Ranking *rank, int numProdutos, int *vetorAdquiridos, int k);

std::vector<int> recomendar(ListaCompras *lista, float **matrizSimilaridade, int indiceCliente, int k);
std::vector<int> recomendarCSR(const CSR& compras, const CSR& similaridade, int indiceCliente, int k);

void printarRecomendacoes(ListaCompras *lista,  int k, char *codigos[], int modo);

#endif