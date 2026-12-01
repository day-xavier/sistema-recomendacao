#include <stdio.h>
#include <iostream>
#include <ctime>

using namespace std;

#include "CSR.h"
#include "similaridade.h"

CSR matrizComprasCSR(const ListaCompras& lista) {
    int n = lista.codigoClientes.size();
    int m = lista.produtos.size();
    int **densa = montarMatrizCompras(lista);

    CSR matrizCSR;
    matrizCSR.numLinhas = n;
    matrizCSR.numColunas = m;
    int naoNulos = 0;
    matrizCSR.row_ptr.push_back(0);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (densa[i][j] != 0) {
                matrizCSR.values.push_back(densa[i][j]);
                matrizCSR.col_index.push_back(j);
                naoNulos++;
            }
        }
        matrizCSR.row_ptr.push_back(naoNulos);
    }

    liberarMatrizInt(densa, n);
    return matrizCSR;
}

float intersecaoCSR(const CSR& matriz, int i, int j) {
    float soma = 0.0;

    int inicioI = matriz.row_ptr[i];
    int fimI = matriz.row_ptr[i + 1];
    int inicioJ = matriz.row_ptr[j];
    int fimJ = matriz.row_ptr[j + 1];

    int indiceI = inicioI;
    int indiceJ = inicioJ;

    while (indiceI < fimI && indiceJ < fimJ) {
        if (matriz.col_index[indiceI] == matriz.col_index[indiceJ]) {
            soma += matriz.values[indiceI] * matriz.values[indiceJ];
            indiceI++;
            indiceJ++;
        } else if (matriz.col_index[indiceI] < matriz.col_index[indiceJ]) {
            indiceI++;
        } else {
            indiceJ++;
        }
    }

    return soma;
}

CSR multiplicarPorTranspostaCSR(const CSR& matriz) {
    CSR resultado;
    resultado.numLinhas = matriz.numLinhas;
    resultado.numColunas = matriz.numLinhas;
    int naoNulos = 0;
    resultado.row_ptr.push_back(0);

    for (int i = 0; i < matriz.numLinhas; i++) {
        for (int j = 0; j < matriz.numLinhas; j++) {
            float soma = intersecaoCSR(matriz, i, j);
            if (soma != 0) {
                resultado.values.push_back(soma);
                resultado.col_index.push_back(j);
                naoNulos++;
            }
        }
        resultado.row_ptr.push_back(naoNulos);
    }

    return resultado;
}

CSR calcularSimilaridadeCSR(const CSR& comprasCsr) {
    CSR similaridade = multiplicarPorTranspostaCSR(comprasCsr);

    for (int i = 0; i < similaridade.numLinhas; i++) {
        int totalComprasI = comprasCsr.row_ptr[i + 1] - comprasCsr.row_ptr[i];

        for (int idx = similaridade.row_ptr[i]; idx < similaridade.row_ptr[i + 1]; idx++) {
            similaridade.values[idx] = 1 - similaridade.values[idx] / totalComprasI;
        }
    }

    return similaridade;
}

int clienteMaisSimilarEsparsa(const CSR& similaridade, int clienteIndex) {
    if (clienteIndex < 0 || clienteIndex >= similaridade.numLinhas) {
        return -1; 
    }

    float menorSimilaridade = 1.0;
    int clienteMaisSimilarIndex = -1;

    int inicio = similaridade.row_ptr[clienteIndex];
    int fim = similaridade.row_ptr[clienteIndex + 1];

    for (int idx = inicio; idx < fim; idx++) {
        int j = similaridade.col_index[idx];
        float valorSimilaridade = similaridade.values[idx];

        if (j != clienteIndex && valorSimilaridade < menorSimilaridade) {
            menorSimilaridade = valorSimilaridade;
            clienteMaisSimilarIndex = j;
        }
    }

    return clienteMaisSimilarIndex;
}