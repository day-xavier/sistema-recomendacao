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

    float **matrizSimilaridade = NULL;   // usada por padrao e adaptada
    CSR compras;                         // usadas por csr
    CSR similaridade;

    // 1) tempo de montar a similaridade (é aqui que os algoritmos diferem)
    clock_t inicio = clock();
    switch (modo) {
        case PADRAO:
            matrizSimilaridade = calcularSimilaridade(*lista);
            break;
        case EFICIENTE:
            matrizSimilaridade = calcularSimilaridadeEficiente(*lista);
            break;
        case ESPARSA:
            compras = matrizComprasCSR(*lista);
            similaridade = calcularSimilaridadeCSR(compras);
            break;
    }
    cout << "Tempo (similaridade): " << contagemTempo(inicio) << " s" << endl << endl;

    // 2) recomendações, somando só o tempo de calcular (sem contar o de imprimir)
    double tempoRecomendacoes = 0;

    for (int j = 0; codigos[j] != NULL; j++) {
        string codigo(codigos[j]);

        if (lista->indiceClientes.find(codigo) == lista->indiceClientes.end()) {
            cout << "Cliente com codigo " << codigo << " nao encontrado." << endl;
            continue;
        }

        int indiceCliente = lista->indiceClientes[codigo];
        vector<int> recomendacoes;

        clock_t inicioRec = clock();
        if (modo == ESPARSA) {
            recomendacoes = recomendarCSR(compras, similaridade, indiceCliente, k);
        } else {
            recomendacoes = recomendar(lista, matrizSimilaridade, indiceCliente, k);
        }
        tempoRecomendacoes += contagemTempo(inicioRec);

        cout << "Recomendacoes para o cliente " << codigo << ":" << endl;
        for (int i = 0; i < (int) recomendacoes.size(); i++) {
            cout << "  " << (i + 1) << ". " << lista->produtos[recomendacoes[i]] << endl;
        }
        if (recomendacoes.size() == 0) {
            cout << "  Nenhuma recomendacao disponivel." << endl;
        }
        cout << endl;
    }

    cout << "Tempo (recomendacoes): " << tempoRecomendacoes << " s" << endl;
    cout << "-----------------------------------------" << endl << endl;

    if (matrizSimilaridade != NULL) {
        liberarMatrizFloat(matrizSimilaridade, numClientes);
    }
}