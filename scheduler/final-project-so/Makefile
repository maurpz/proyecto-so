CPPFLAGS += -I.
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic
LDLIBS += -pthread

FUENTES = main.cpp captura/recolector.cpp salida/salida_json.cpp salida/en_vivo.cpp \
          algoritmos/planificadores.cpp algoritmos/fcfs.cpp algoritmos/round_robin.cpp \
          algoritmos/prioridad.cpp algoritmos/hrrn.cpp
CABECERAS = modelo.hpp algoritmos/planificadores.hpp salida/archivos_json.hpp

planificador: $(FUENTES) $(CABECERAS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(FUENTES) $(LDLIBS) -o $@

.PHONY: probar
probar: planificador
	python3 pruebas/verificar.py
