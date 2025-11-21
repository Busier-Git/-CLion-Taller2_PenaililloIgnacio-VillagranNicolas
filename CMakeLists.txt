cmake_minimum_required(VERSION 4.0)
project(untitled8)

set(CMAKE_CXX_STANDARD 20)

add_executable(untitled8 main.cpp
        Servicio/SistemaConcierto.cpp
        Servicio/SistemaConcierto.h
        Dominio/Cliente/Asistente.cpp
        Dominio/Cliente/Asistente.h
        Vista/VistaConcierto.cpp
        Vista/VistaConcierto.h
        Dominio/Coleccion/NodoCola.cpp
        Dominio/Coleccion/NodoCola.h
        Dominio/Coleccion/Cola.cpp
        Dominio/Coleccion/Cola.h
        Dominio/Coleccion/ABB/NodoABB.cpp
        Dominio/Coleccion/ABB/NodoABB.h
        Dominio/Coleccion/ABB/ABB.cpp
        Dominio/Coleccion/ABB/ABB.h
        Dominio/Coleccion/Enhebrado/NodoEnhebrado.cpp
        Dominio/Coleccion/Enhebrado/NodoEnhebrado.h
        Dominio/Coleccion/Enhebrado/ArbolEnhebrado.cpp
        Dominio/Coleccion/Enhebrado/ArbolEnhebrado.h)
