#include <pybind11/pybind11.h>
#include <pybind11/stl.h>   

#include "recomendacao.h"

PYBIND11_MODULE(sistema_recomendacao, modulo) {
    modulo.doc() = "Sistema de Recomendacao - integracao Python-C++";

    modulo.def("recomendar_clientes", &recomendar_clientes,
        "Devolve os k produtos recomendados para cada cliente (por indice).");
}