#include <stdlib.h>
#include <iostream>
#include <ctime>
#include <algorithm>

#include "similaridade.h"
#include "CSR.h"

using namespace std;

double contagemTempo(clock_t inicio) {
    return double(clock() - inicio) / CLOCKS_PER_SEC;
}

int **novaMatrizInt(int linhas, int colunas) {
    int **matriz = (int **) malloc(linhas * sizeof(int *));

    for (int i = 0; i < linhas; i++) {
        matriz[i] = (int *) malloc(colunas * sizeof(int));

        for (int j = 0; j < colunas; j++) {
            matriz[i][j] = 0;
        }
    }

    return matriz;
}

float **novaMatrizFloat(int linhas, int colunas) {
    float **matriz = (float **) malloc(linhas * sizeof(float *));

    for (int i = 0; i < linhas; i++) {
        matriz[i] = (float *) malloc(colunas * sizeof(float));

        for (int j = 0; j < colunas; j++) {
            matriz[i][j] = 0.0;
        }
    }

    return matriz;
}

void liberarMatrizInt(int **matriz, int linhas) {
    for (int i = 0; i < linhas; i++) {
        free(matriz[i]);
    }
    free(matriz);
}

void liberarMatrizFloat(float **matriz, int linhas) {
    for (int i = 0; i < linhas; i++) {
        free(matriz[i]);
    }
    free(matriz);
}

int **montarMatrizCompras(const ListaCompras& lista) {
    int numClientes = lista.codigoClientes.size();
    int numProdutos = lista.produtos.size();

    int **matrizCompras = novaMatrizInt(numClientes, numProdutos);

    for (int i = 0; i < numClientes; i++) {
        for (int p: lista.compras[i]) {
            matrizCompras[i][p] = 1;
        }
    }

    return matrizCompras;
}

int **transposta(int **matriz, int linhas, int colunas) {
    int **matrizTransposta = novaMatrizInt(colunas, linhas);

    for (int i = 0; i < linhas; i++) {
        for (int j = 0; j < colunas; j++) {
            matrizTransposta[j][i] = matriz[i][j];
        }
    }

    return matrizTransposta;
}

int **multiplicar(int **matrizA, int **matrizB, int linhasA, int colunasA, int colunasB) {
    int **resultado = novaMatrizInt(linhasA, colunasB);

    for (int i = 0; i < linhasA; i++) {
        for (int j = 0; j < colunasB; j++) {
            for (int k = 0; k < colunasA; k++) {
                resultado[i][j] += matrizA[i][k] * matrizB[k][j];
            }
        }
    }

    return resultado;
}

float **calcularSimilaridade(const ListaCompras& lista) {
    int numClientes = lista.codigoClientes.size();
    int numProdutos = lista.produtos.size();

    int **matrizCompras = montarMatrizCompras(lista);
    int **matrizTransposta = transposta(matrizCompras, numClientes, numProdutos);
    int **matrizProduto = multiplicar(matrizCompras, matrizTransposta, numClientes, numProdutos, numClientes);

    float **matrizSimilaridade = novaMatrizFloat(numClientes, numClientes);

    for (int i = 0; i < numClientes; i++) {
        for (int j = 0; j < numClientes; j++) {
            int intersecao = matrizProduto[i][j];
            int totalComprasI = matrizProduto[i][i];

            if (totalComprasI > 0) {
                matrizSimilaridade[i][j] = 1 - (float) intersecao / totalComprasI;
            } else {
                matrizSimilaridade[i][j] = 1.0;
            }
        }
    }

    liberarMatrizInt(matrizCompras, numClientes);
    liberarMatrizInt(matrizTransposta, numProdutos);
    liberarMatrizInt(matrizProduto, numClientes);

    return matrizSimilaridade;
}

int clienteMaisSimilar(float **matrizSimilaridade, int numClientes, int clienteIndex) {

    if (clienteIndex < 0 || clienteIndex >= numClientes) {
        return -1; 
    }

    float menorSimilaridade = 1.0;
    int clienteMaisSimilarIndex = -1;

    for (int j = 0; j < numClientes; j++) {
        if (j != clienteIndex && matrizSimilaridade[clienteIndex][j] < menorSimilaridade) {
            menorSimilaridade = matrizSimilaridade[clienteIndex][j];
            clienteMaisSimilarIndex = j;
        }
    }

    return clienteMaisSimilarIndex;
}

int **calculoMatrizEficiente(int **matrizA, int linhasA, int colunasA){
    int **matrizEficaz = novaMatrizInt(linhasA, linhasA);

    for (int i = 0; i < linhasA; i++) {
        for (int j = i; j < linhasA; j++) {
            int soma = 0;

            for (int k = 0; k < colunasA; k++) {
                soma += matrizA[i][k] * matrizA[j][k];
            }

            matrizEficaz[i][j] = soma;
            matrizEficaz[j][i] = soma;
        }
    }

    return matrizEficaz;
}

float **calcularSimilaridadeEficiente(const ListaCompras& lista) {
    int numClientes = lista.codigoClientes.size();
    int numProdutos = lista.produtos.size();

    int **matrizCompras = montarMatrizCompras(lista);
    int **matrizProduto = calculoMatrizEficiente(matrizCompras, numClientes, numProdutos);

    float **matrizSimilaridade = novaMatrizFloat(numClientes, numClientes);

    for (int i = 0; i < numClientes; i++) {
        for (int j = 0; j < numClientes; j++) {
            int intersecao = matrizProduto[i][j];
            int totalComprasI = matrizProduto[i][i];

            if (totalComprasI > 0) {
                matrizSimilaridade[i][j] = 1 - (float) intersecao / totalComprasI;
            } else {
                matrizSimilaridade[i][j] = 1.0;
            }
        }
    }

    liberarMatrizInt(matrizCompras, numClientes);
    liberarMatrizInt(matrizProduto, numClientes);

    return matrizSimilaridade;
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

void printarSimilaridade(ListaCompras *lista, char *codigos[], int modo) {
    int numClientes = lista->codigoClientes.size();

    switch (modo) {
        case PADRAO:    cout << "=== Similaridade padrao (Entrega 2) ===" << endl; break;
        case EFICIENTE: cout << "=== Similaridade eficiente (Entrega 4) ===" << endl; break;
        case ESPARSA:   cout << "=== Similaridade esparsa CSR (Entrega 5) ===" << endl; break;
    }
    cout << "Numero de clientes: " << numClientes << endl;
    cout << "Numero de produtos: " << lista->produtos.size() << endl;

    float **matrizSimilaridade = NULL;
    CSR similaridadeCSR;

    clock_t inicio = clock();
    if (modo == ESPARSA) {
        CSR comprasCSR = matrizComprasCSR(*lista);
        similaridadeCSR = calcularSimilaridadeCSR(comprasCSR);
    } else if (modo == PADRAO) {
        matrizSimilaridade = calcularSimilaridade(*lista);
    } else {
        matrizSimilaridade = calcularSimilaridadeEficiente(*lista);
    }
    cout << "Tempo: " << contagemTempo(inicio) << " s" << endl;

    for (int i = 0; codigos[i] != NULL; i++) {
        string codigo(codigos[i]);
        if (lista->indiceClientes.find(codigo) == lista->indiceClientes.end()) {
            cout << "Cliente " << codigo << " nao encontrado." << endl;
            continue;
        }
        int clienteIndex = lista->indiceClientes[codigo];

        int maisSimilar;
        float s = 1.0;
        if (modo == ESPARSA) {
            maisSimilar = clienteMaisSimilarEsparsa(similaridadeCSR, clienteIndex);
            for (int idx = similaridadeCSR.row_ptr[clienteIndex]; idx < similaridadeCSR.row_ptr[clienteIndex + 1]; idx++) {
                if (similaridadeCSR.col_index[idx] == maisSimilar) {
                    s = similaridadeCSR.values[idx];
                }
            }
        } else {
            maisSimilar = clienteMaisSimilar(matrizSimilaridade, numClientes, clienteIndex);
            if (maisSimilar != -1) {
                s = matrizSimilaridade[clienteIndex][maisSimilar];
            }
        }

        if (maisSimilar != -1) {
            cout << "Cliente mais similar ao cliente " << codigo << ": "
                 << lista->codigoClientes[maisSimilar] << " (S = " << s << ")" << endl;
        } else {
            cout << "Cliente " << codigo << " nao possui clientes similares." << endl;
        }
    }

    if (matrizSimilaridade != NULL) {
        liberarMatrizFloat(matrizSimilaridade, numClientes);
    }
}
