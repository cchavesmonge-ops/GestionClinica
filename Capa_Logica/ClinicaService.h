#ifndef CLINICASERVICE_H
#define CLINICASERVICE_H

#include <vector>
#include <string>
#include "../Capa_Dominio/Entidades.h"

using namespace ClinicaDominio;

struct ResultadoBusqueda
{
    int indice = -1;
    long long comparaciones = 0;
    double tiempo_ms = 0.0;
};

struct ResultadoOrdenamiento
{
    long long comparaciones = 0;
    long long intercambios = 0;
    double tiempo_ms = 0.0;
};

class ClinicaService
{
private:

    std::vector<Paciente> heap;
    std::vector<Consulta> listaConsultas;

    NodoDiagnostico* raizDiagnosticos = nullptr;

    void heapify_up(int index);
    void heapify_down(int index);

    NodoDiagnostico* insertarNodo(NodoDiagnostico* nodo, const std::string& enfermedad);
    bool buscarNodo(NodoDiagnostico* nodo, const std::string& enfermedad) const;
    void inordenNodo(NodoDiagnostico* nodo, std::vector<std::string>& resultado) const;
    void liberarNodo(NodoDiagnostico* nodo);

public:

    ClinicaService();
    ~ClinicaService();

    // Cola de prioridad
    void encolar(const Paciente& p);
    Paciente desencolar();
    bool estaVacia() const;
    std::vector<Paciente> obtenerPacientesEnCola() const;

    // Busquedas
    ResultadoBusqueda busquedaLineal(
        const std::vector<Paciente>& datos,
        const std::string& cedula);

    ResultadoBusqueda busquedaBinaria(
        const std::vector<Paciente>& datos,
        const std::string& cedula);

    std::vector<Paciente> buscarPorNombre(
        const std::vector<Paciente>& datos,
        const std::string& texto);

    std::vector<Paciente> buscarPorEdad(
        const std::vector<Paciente>& datos,
        int minEdad,
        int maxEdad);

    std::vector<Paciente> buscarPorPrioridad(
        const std::vector<Paciente>& datos,
        int prioridad);

    // Consultas
    void registrarConsulta(const Consulta& c);
    std::vector<Consulta> buscarConsultasPorGravedad(int gravedad);

    // Ordenamientos
    ResultadoOrdenamiento bubbleSort(std::vector<Paciente>& datos);
    ResultadoOrdenamiento selectionSort(std::vector<Paciente>& datos);
    ResultadoOrdenamiento insertionSort(std::vector<Paciente>& datos);
    ResultadoOrdenamiento quickSort(std::vector<Paciente>& datos);

    void ordenarPorNombre(std::vector<Paciente>& datos);
    void ordenarPorEdad(std::vector<Paciente>& datos);
    void ordenarPorPrioridad(std::vector<Paciente>& datos);

    // Árbol
    void insertarDiagnostico(const std::string& enfermedad);
    bool buscarDiagnostico(const std::string& enfermedad) const;
    std::vector<std::string> recorridoInorden() const;
};

#endif