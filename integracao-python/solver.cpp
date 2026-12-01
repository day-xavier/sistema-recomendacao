#include <pybind11/pybind11.h>
#include <pybind11/stl.h>   // converte list/tuple/dict do Python <-> vector/map do C++

#include <vector>

#include "listaCompras.h"
#include "similaridade.h"
#include "recomendacao.h"
#include "CSR.h"
#include <tuple>
#include <map>
#include <string>
using namespace std;

namespace py = pybind11;

typedef tuple<vector<vector<int> >, vector<string>, map<string, int>, vector<string> > DadosPy;

ListaCompras monta_lista(const DadosPy& dados) {
    ListaCompras lista;
    lista.compras        = get<0>(dados);
    lista.codigoClientes = get<1>(dados);
    lista.indiceClientes = get<2>(dados);
    lista.produtos       = get<3>(dados);
    return lista;
}

vector<char *> monta_ponteiros(vector<string>& codigos) {
    vector<char *> ponteiros;
    for (int i = 0; i < (int) codigos.size(); i++) {
        ponteiros.push_back(&codigos[i][0]);
    }
    ponteiros.push_back(NULL);  
    return ponteiros;
}

void printar_similaridade(const DadosPy& dados, vector<string> codigos) {
    ListaCompras lista = monta_lista(dados);
    vector<char *> ponteiros = monta_ponteiros(codigos);
    printarSimilaridade(&lista, &ponteiros[0]);
}

void printar_eficiencia(const DadosPy& dados, vector<string> codigos) {
    ListaCompras lista = monta_lista(dados);
    vector<char *> ponteiros = monta_ponteiros(codigos);
    printarSimilaridadeEficiente(&lista, &ponteiros[0]);
}

void printar_recomendacao(const DadosPy& dados, int k, vector<string> codigos, int modo) {
    ListaCompras lista = monta_lista(dados);
    vector<char *> ponteiros = monta_ponteiros(codigos);
    printarRecomendacoes(&lista, k, &ponteiros[0], modo);
}

vector<vector<int>> recomendar_clientes(vector<vector<int>> compras, int numProdutos, vector<int> clientes, int k, int modo) {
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

PYBIND11_MODULE(sistema_recomendacao, modulo) {
    modulo.doc() = "Sistema de Recomendacao - integracao Python-C++";

    modulo.attr("PADRAO")    = (int) PADRAO;
    modulo.attr("EFICIENTE") = (int) EFICIENTE;
    modulo.attr("ESPARSA")   = (int) ESPARSA;

    modulo.def("printar_similaridade", &printar_similaridade,
        "Mostra o cliente mais similar a cada codigo (algoritmo padrao).");

    modulo.def("printar_eficiencia", &printar_eficiencia,
        "Mostra o cliente mais similar a cada codigo (algoritmo eficiente).");

    modulo.def("printar_recomendacao", &printar_recomendacao,
        "Mostra os k produtos mais bem recomendados para cada codigo de cliente.");

    modulo.def("recomendar_clientes", &recomendar_clientes,
        "Devolve os k produtos recomendados para cada cliente (por indice).");
}