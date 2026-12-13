cmake_minimum_required(VERSION 3.20)
project(TrabalhoPOO)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(TrabalhoPOO
        main.cpp
        ecra/Ecra.h
        ecra/Ecra.cpp
        fabrica/Fabrica.h
        fabrica/Fabrica.cpp
        engenheiros/Engenheiro.h
        engenheiros/Engenheiro.cpp
        terreno/Terreno.cpp
        terreno/Terreno.h
        posicao/Coordenada.cpp
        posicao/Coordenada.h
        posicao/Posicao.cpp
        posicao/Posicao.h
        vista/VistaFabrica.h
        vista/VistaFabrica.cpp
        settings/Settings.h
        comandos/Comando.h
        comandos/Comando.cpp
        comandos/Interpretador.h
        comandos/Interpretador.cpp
        comandos/ComandosGerais.h
        comandos/ComandosGerais.cpp
        comandos/ComandosFabrica.h
        comandos/ComandosFabrica.cpp
        comandos/ComandosGestao.h
        comandos/ComandosGestao.cpp
        comandos/ComandosSimulacao.h
        comandos/ComandosSimulacao.cpp
        itens/Item.h
        itens/Item.cpp
        itens/TiposItem.h
        itens/TiposItem.cpp
        itens/ItemGuardado.h
        itens/ItemGuardado.cpp
        maquinas/Maquina.h
        maquinas/Maquina.cpp
        maquinas/TiposMaquina.h
        maquinas/TiposMaquina.cpp
        maquinas/Silo.h
        maquinas/Silo.cpp)

if(MSVC)
    target_compile_options(TrabalhoPOO PRIVATE /W4)
else()
    target_compile_options(TrabalhoPOO PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Woverloaded-virtual -Wnon-virtual-dtor)
endif()
