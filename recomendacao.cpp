#include "recomendacao.h"
#include "similaridade.h"

#include <iostream>
#include <stdlib.h>
#include <algorithm>
#include <ctime>

using namespace std;

int *analogos(float **matrizSimilaridade, int clientes, int indiceCliente, int *numAnalogos){
    int *vetorAnalogos = (int *) malloc(clientes* sizeof(int));

    int contador = 0;
    for (int i=0; i<clientes; i++){
        if (i !=indiceCliente && matrizSimilaridade[indiceCliente][i] < 1){
            vetorAnalogos[contador] = i;
            contador += 1;
        }
    }

    *numAnalogos = contador;
    return vetorAnalogos;
}

int *jaAdquiridos(ListaCompras *lista, int indiceCliente){
    int qtdProdutos = lista->produtos.size();

    int *adquiridos = (int *) malloc(qtdProdutos * sizeof(int));

    for (int i = 0; i < qtdProdutos; i++) {
        adquiridos[i] = 0;
    }

    for (int i = 0; i < (int) lista->compras[indiceCliente].size(); i++) {
        int indiceproduto = lista->compras[indiceCliente][i];
        adquiridos[indiceproduto] = 1;
    }

    return adquiridos;
}

Ranking *criarRank(int numProd){
    Ranking *rank = (Ranking *) malloc(numProd * sizeof(Ranking));

    for (int i = 0; i < numProd; i++) {
        rank[i].produto = i;
        rank[i].rank = 1.0;
    }

    return rank;
}

void atualizarRank(ListaCompras *lista, float **matrizSimilaridade, int indiceCliente, int *vetorAnalogos, int numAnalogos, int *vetorAdquiridos, Ranking *rank){
    for (int i = 0; i < numAnalogos; i++) {
        int vizinho = vetorAnalogos[i];
        float similaridade = matrizSimilaridade[indiceCliente][vizinho];

        for (int j = 0; j < (int)lista->compras[vizinho].size(); j++) {
            int produto = lista->compras[vizinho][j];

            if (vetorAdquiridos[produto] == 0) {
                rank[produto].rank *= similaridade;
            }
        }
    }
}

bool compararRank(const Ranking &a, const Ranking &b) {
    return a.rank < b.rank;
}

std::vector<int> melhoresCandidatos(Ranking *rank, int numProdutos, int *vetorAdquiridos, int k){
    int *escolhido = (int *) malloc(numProdutos * sizeof(int));
    for (int p = 0; p < numProdutos; p++) {
        escolhido[p] = 0;
    }

    std::vector<int> candidatos;

    for (int rodada = 0; rodada < k; rodada++) {
        int melhor = -1;

        for (int p = 0; p < numProdutos; p++) {
            if (escolhido[p] == 1 || vetorAdquiridos[p] == 1 || rank[p].rank >= 1.0) {
                continue;
            }
            if (melhor == -1 || rank[p].rank < rank[melhor].rank) {
                melhor = p;
            }
        }

        if (melhor == -1) {
            break;
        }

        escolhido[melhor] = 1;
        candidatos.push_back(rank[melhor].produto);
    }

    free(escolhido);
    return candidatos;
}


std::vector<int> recomendar(ListaCompras *lista, float **matrizSimilaridade, int indiceCliente, int k){
    int numClientes = lista->codigoClientes.size();
    int numProdutos = lista->produtos.size();

    int *vetorAnalogos;
    int numAnalogos;
    vetorAnalogos = analogos(matrizSimilaridade, numClientes, indiceCliente, &numAnalogos);

    int *vetorAdquiridos = jaAdquiridos(lista, indiceCliente);

    Ranking *rank = criarRank(numProdutos);
    atualizarRank(lista, matrizSimilaridade, indiceCliente, vetorAnalogos, numAnalogos, vetorAdquiridos, rank);

    std::vector<int> recomendacoes = melhoresCandidatos(rank, numProdutos, vetorAdquiridos, k);

    free(vetorAnalogos);
    free(vetorAdquiridos);
    free(rank);

    return recomendacoes;
}


std::vector<int> recomendarCSR(const CSR& compras, const CSR& similaridade, int indiceCliente, int k){
    int numProdutos = compras.numColunas;

    int *vetorAdquiridos = (int *) malloc(numProdutos * sizeof(int));
    for (int p = 0; p < numProdutos; p++) {
        vetorAdquiridos[p] = 0;
    }
    for (int q = compras.row_ptr[indiceCliente]; q < compras.row_ptr[indiceCliente + 1]; q++) {
        vetorAdquiridos[compras.col_index[q]] = 1;
    }

    Ranking *rank = criarRank(numProdutos);

    for (int idx = similaridade.row_ptr[indiceCliente]; idx < similaridade.row_ptr[indiceCliente + 1]; idx++) {
        int analogos = similaridade.col_index[idx];
        if (analogos == indiceCliente) {
            continue;   
        }
        float s = similaridade.values[idx];

        for (int q = compras.row_ptr[analogos]; q < compras.row_ptr[analogos+ 1]; q++) {
            int produto = compras.col_index[q];
            if (vetorAdquiridos[produto] == 0) {
                rank[produto].rank *= s;
            }
        }
    }

    std::vector<int> recomendacoes = melhoresCandidatos(rank, numProdutos, vetorAdquiridos, k);

    free(vetorAdquiridos);
    free(rank);

    return recomendacoes;
}

std::vector<std::vector<int>> recomendar_clientes(std::vector<std::vector<int>> compras, int numProdutos, std::vector<int> clientes, int k, int modo) {
    ListaCompras lista;
    lista.compras = compras;

    lista.codigoClientes.resize(compras.size());
    lista.produtos.resize(numProdutos);

    vector<vector<int>> resultado;

    if (modo == ESPARSA) {
        CSR comprasCSR = matrizComprasCSR(lista);
        CSR similaridade = calcularSimilaridadeCSR(comprasCSR);

        for (int i = 0; i < (int) clientes.size(); i++) {
            resultado.push_back(recomendarCSR(comprasCSR, similaridade, clientes[i], k));
        }

    } else {
        float **matrizSimilaridade;
        if (modo == PADRAO) {
            matrizSimilaridade = calcularSimilaridade(lista);
        } else {
            matrizSimilaridade = calcularSimilaridadeEficiente(lista);
        }

        for (int i = 0; i < (int) clientes.size(); i++) {
            resultado.push_back(recomendar(&lista, matrizSimilaridade, clientes[i], k));
        }

        liberarMatrizFloat(matrizSimilaridade, (int) lista.codigoClientes.size());
        }
        
        return resultado;
}

void printarRecomendacoes(ListaCompras *lista, int k, char *codigos[], int modo) {
    int numClientes = lista->codigoClientes.size();

    switch (modo) {
        case PADRAO:
            cout << "=== Matriz padrao (Entrega 2) ===" << endl;
            break;
        case EFICIENTE:
            cout << "=== Matriz eficiente (Entrega 4) ===" << endl;
            break;
        case ESPARSA:
            cout << "=== Matriz esparsa CSR (Entrega 5) ===" << endl;
            break;
    }

    cout << "Numero de clientes: " << numClientes << endl;
    cout << "Numero de produtos: " << lista->produtos.size() << endl;

    vector<int> indices;
    vector<string> codigosValidos;
    for (int j = 0; codigos[j] != NULL; j++) {
        string codigo(codigos[j]);
        if (lista->indiceClientes.find(codigo) == lista->indiceClientes.end()) {
            cout << "Cliente com codigo " << codigo << " nao encontrado." << endl;
            continue;
        }
        indices.push_back(lista->indiceClientes[codigo]);
        codigosValidos.push_back(codigo);
    }

    clock_t inicio = clock();
    vector<vector<int>> resultado = recomendar_clientes(lista->compras, (int) lista->produtos.size(), indices, k, modo);
    cout << "Tempo: " << contagemTempo(inicio) << " s" << endl << endl;

    for (int i = 0; i < (int) codigosValidos.size(); i++) {
        cout << "Recomendacoes para o cliente " << codigosValidos[i] << ":" << endl;
        for (int j = 0; j < (int) resultado[i].size(); j++) {
            cout << "  " << (j + 1) << ". " << lista->produtos[resultado[i][j]] << endl;
        }
        if (resultado[i].size() == 0) {
            cout << "  Nenhuma recomendacao disponivel." << endl;
        }
        cout << endl;
    }
    cout << "-----------------------------------------" << endl << endl;
}