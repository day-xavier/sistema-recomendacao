#include <pybind11/pybind11.h>
#include <pybind11/stl.h>   // converte list/tuple/dict do Python <-> vector/map do C++

#include "recomendacao.h"

PYBIND11_MODULE(sistema_recomendacao, modulo) {
    modulo.doc() = "Sistema de Recomendacao - integracao Python-C++";

    modulo.attr("PADRAO")    = (int) PADRAO;
    modulo.attr("EFICIENTE") = (int) EFICIENTE;
    modulo.attr("ESPARSA")   = (int) ESPARSA;

    modulo.def("recomendar_clientes", &recomendar_clientes,
        "Devolve os k produtos recomendados para cada cliente (por indice).");
}