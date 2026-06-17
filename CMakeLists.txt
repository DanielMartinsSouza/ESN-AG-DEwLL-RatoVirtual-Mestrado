cmake_minimum_required(VERSION 4.2)
project(ESN_AG_DEwLL_RatoVirtual)

set(CMAKE_CXX_STANDARD 20)

add_executable(ESN_AG_DEwLL_RatoVirtual main.cpp
        src/evolutionary-algorithms/genetic-algorithm/genetic_algorithm.cpp
        src/parameters/parameters.cpp
        src/parameters/parameters.h
        src/utils/utils_functions.cpp
        src/core/ESN.cpp
        src/core/ESN.h
        src/core/Random.cpp
        src/core/Random.h
        src/core/nr_ran.cpp
        src/core/nr_ran.h
        src/utils/files.cpp
        src/evolutionary-algorithms/fitness.cpp
        src/core/Simulador.cpp
        src/core/Simulador.h
        src/evolutionary-algorithms/genetic-algorithm/ga_estatistica.cpp
        src/evolutionary-algorithms/genetic-algorithm/ga_geracao.cpp
        src/evolutionary-algorithms/genetic-algorithm/ga_selecao.cpp
        src/evolutionary-algorithms/genetic-algorithm/ga_reproducao.cpp
        src/evolutionary-algorithms/differential-evolution-with-linkage-learning/differential_evolution_with_Linkage_Learning.cpp
        src/core/estVIG2.cpp
        src/core/estVIG2.h
        src/evolutionary-algorithms/differential-evolution-with-linkage-learning/de_estatistica.cpp
        src/evolutionary-algorithms/differential-evolution-with-linkage-learning/de_reproducao.cpp
        src/core/Graph.cpp
        src/core/Graph.h
        src/evolutionary-algorithms/differential-evolution-with-linkage-learning/de_linkage_learning.cpp
        src/evolutionary-algorithms/differential-evolution-with-linkage-learning/de_geracao.cpp
)
