#pragma once

#include "modelo.hpp"

void guardarEstadoEnVivo(const std::string& estado, const std::vector<Proceso>& procesos,
                        Tiempo quantum, const std::string& mensaje = "");
