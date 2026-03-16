#include "ClinicaService.h"

#include <algorithm>
#include <chrono>
#include <stdexcept>

using namespace std;

ClinicaService::ClinicaService() = default;

ClinicaService::~ClinicaService()
{
    liberarNodo(raizDiagnosticos);
}

//////////////////////////////////////////////////////////
// HEAP
//////////////////////////////////////////////////////////

void ClinicaService::heapify_up(int index)
{
    while (index > 0)
    {
        int parent = (index - 1) / 2;

        if (heap[index].prioridad < heap[parent].prioridad)
        {
            swap(heap[index], heap[parent]);
            index = parent;
        }
        else
            break;
    }
}

void ClinicaService::heapify_down(int index)
{
    int size = static_cast<int>(heap.size());

    while (true)
    {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int smallest = index;

        if (left < size && heap[left].prioridad < heap[smallest].prioridad)
            smallest = left;

        if (right < size && heap[right].prioridad < heap[smallest].prioridad)
            smallest = right;

        if (smallest != index)
        {
            swap(heap[index], heap[smallest]);
            index = smallest;
        }
        else
            break;
    }
}

void ClinicaService::encolar(const Paciente& p)
{
    heap.push_back(p);
    heapify_up(static_cast<int>(heap.size()) - 1);
}

Paciente ClinicaService::desencolar()
{
    if (heap.empty())
        throw runtime_error("Cola vacía");

    Paciente primero = heap[0];

    heap[0] = heap.back();
    heap.pop_back();

    if (!heap.empty())
        heapify_down(0);

    return primero;
}

bool ClinicaService::estaVacia() const
{
    return heap.empty();
}

vector<Paciente> ClinicaService::obtenerPacientesEnCola() const
{
    return heap;
}

//////////////////////////////////////////////////////////
// BUSQUEDAS
//////////////////////////////////////////////////////////

ResultadoBusqueda ClinicaService::busquedaLineal(
    const vector<Paciente>& datos,
    const string& cedula)
{
    ResultadoBusqueda r;

    auto inicio = chrono::high_resolution_clock::now();

    for (size_t i = 0; i < datos.size(); i++)
    {
        r.comparaciones++;

        if (datos[i].cedula == cedula)
        {
            r.indice = static_cast<int>(i);
            break;
        }
    }

    auto fin = chrono::high_resolution_clock::now();
    r.tiempo_ms = chrono::duration<double, milli>(fin - inicio).count();

    return r;
}

ResultadoBusqueda ClinicaService::busquedaBinaria(
    const vector<Paciente>& datos,
    const string& cedula)
{
    ResultadoBusqueda r;

    int left = 0;
    int right = static_cast<int>(datos.size()) - 1;

    auto inicio = chrono::high_resolution_clock::now();

    while (left <= right)
    {
        int mid = (left + right) / 2;
        r.comparaciones++;

        if (datos[mid].cedula == cedula)
        {
            r.indice = mid;
            break;
        }

        if (datos[mid].cedula < cedula)
            left = mid + 1;
        else
            right = mid - 1;
    }

    auto fin = chrono::high_resolution_clock::now();
    r.tiempo_ms = chrono::duration<double, milli>(fin - inicio).count();

    return r;
}

vector<Paciente> ClinicaService::buscarPorNombre(
    const vector<Paciente>& datos,
    const string& texto)
{
    vector<Paciente> r;

    for (const auto& p : datos)
    {
        if (p.nombre.find(texto) != string::npos)
            r.push_back(p);
    }

    return r;
}

vector<Paciente> ClinicaService::buscarPorEdad(
    const vector<Paciente>& datos,
    int minEdad,
    int maxEdad)
{
    vector<Paciente> r;

    for (const auto& p : datos)
    {
        if (p.edad >= minEdad && p.edad <= maxEdad)
            r.push_back(p);
    }

    return r;
}

vector<Paciente> ClinicaService::buscarPorPrioridad(
    const vector<Paciente>& datos,
    int prioridad)
{
    vector<Paciente> r;

    for (const auto& p : datos)
    {
        if (p.prioridad == prioridad)
            r.push_back(p);
    }

    return r;
}

//////////////////////////////////////////////////////////
// CONSULTAS
//////////////////////////////////////////////////////////

void ClinicaService::registrarConsulta(const Consulta& c)
{
    listaConsultas.push_back(c);
}

vector<Consulta> ClinicaService::buscarConsultasPorGravedad(int gravedad)
{
    vector<Consulta> resultado;

    for (const auto& c : listaConsultas)
    {
        if (c.gravedad == gravedad)
            resultado.push_back(c);
    }

    return resultado;
}

//////////////////////////////////////////////////////////
// ORDENAMIENTO POR CAMPOS
//////////////////////////////////////////////////////////

void ClinicaService::ordenarPorNombre(vector<Paciente>& datos)
{
    sort(datos.begin(), datos.end(),
        [](const Paciente& a, const Paciente& b)
        {
            return a.nombre < b.nombre;
        });
}

void ClinicaService::ordenarPorEdad(vector<Paciente>& datos)
{
    sort(datos.begin(), datos.end(),
        [](const Paciente& a, const Paciente& b)
        {
            return a.edad < b.edad;
        });
}

void ClinicaService::ordenarPorPrioridad(vector<Paciente>& datos)
{
    sort(datos.begin(), datos.end(),
        [](const Paciente& a, const Paciente& b)
        {
            return a.prioridad < b.prioridad;
        });
}

//////////////////////////////////////////////////////////
// ARBOL DIAGNOSTICOS
//////////////////////////////////////////////////////////

NodoDiagnostico* ClinicaService::insertarNodo(
    NodoDiagnostico* nodo,
    const string& enfermedad)
{
    if (!nodo)
        return new NodoDiagnostico(enfermedad);

    if (enfermedad < nodo->enfermedad)
        nodo->izquierda = insertarNodo(nodo->izquierda, enfermedad);
    else if (enfermedad > nodo->enfermedad)
        nodo->derecha = insertarNodo(nodo->derecha, enfermedad);
    else
        nodo->frecuencia++;

    return nodo;
}

void ClinicaService::insertarDiagnostico(const string& enfermedad)
{
    raizDiagnosticos = insertarNodo(raizDiagnosticos, enfermedad);
}

bool ClinicaService::buscarNodo(
    NodoDiagnostico* nodo,
    const string& enfermedad) const
{
    if (!nodo)
        return false;

    if (nodo->enfermedad == enfermedad)
        return true;

    if (enfermedad < nodo->enfermedad)
        return buscarNodo(nodo->izquierda, enfermedad);

    return buscarNodo(nodo->derecha, enfermedad);
}

bool ClinicaService::buscarDiagnostico(const string& enfermedad) const
{
    return buscarNodo(raizDiagnosticos, enfermedad);
}

void ClinicaService::inordenNodo(
    NodoDiagnostico* nodo,
    vector<string>& resultado) const
{
    if (!nodo)
        return;

    inordenNodo(nodo->izquierda, resultado);
    resultado.push_back(nodo->enfermedad);
    inordenNodo(nodo->derecha, resultado);
}

vector<string> ClinicaService::recorridoInorden() const
{
    vector<string> resultado;
    inordenNodo(raizDiagnosticos, resultado);
    return resultado;
}

void ClinicaService::liberarNodo(NodoDiagnostico* nodo)
{
    if (!nodo)
        return;

    liberarNodo(nodo->izquierda);
    liberarNodo(nodo->derecha);

    delete nodo;
}
//////////////////////////////////////////////////////////
// ORDENAMIENTOS (IMPLEMENTACIONES NECESARIAS)
//////////////////////////////////////////////////////////

ResultadoOrdenamiento ClinicaService::bubbleSort(std::vector<Paciente>& datos)
{
    ResultadoOrdenamiento r;

    auto inicio = std::chrono::high_resolution_clock::now();

    for (size_t i = 0; i < datos.size(); i++)
    {
        for (size_t j = 0; j < datos.size() - i - 1; j++)
        {
            r.comparaciones++;

            if (datos[j].cedula > datos[j + 1].cedula)
            {
                std::swap(datos[j], datos[j + 1]);
                r.intercambios++;
            }
        }
    }

    auto fin = std::chrono::high_resolution_clock::now();
    r.tiempo_ms =
        std::chrono::duration<double, std::milli>(fin - inicio).count();

    return r;
}

ResultadoOrdenamiento ClinicaService::selectionSort(std::vector<Paciente>& datos)
{
    ResultadoOrdenamiento r;

    auto inicio = std::chrono::high_resolution_clock::now();

    for (size_t i = 0; i < datos.size(); i++)
    {
        size_t minIndex = i;

        for (size_t j = i + 1; j < datos.size(); j++)
        {
            r.comparaciones++;

            if (datos[j].cedula < datos[minIndex].cedula)
                minIndex = j;
        }

        if (minIndex != i)
        {
            std::swap(datos[i], datos[minIndex]);
            r.intercambios++;
        }
    }

    auto fin = std::chrono::high_resolution_clock::now();
    r.tiempo_ms =
        std::chrono::duration<double, std::milli>(fin - inicio).count();

    return r;
}

ResultadoOrdenamiento ClinicaService::insertionSort(std::vector<Paciente>& datos)
{
    ResultadoOrdenamiento r;

    auto inicio = std::chrono::high_resolution_clock::now();

    for (size_t i = 1; i < datos.size(); i++)
    {
        Paciente key = datos[i];
        int j = static_cast<int>(i) - 1;

        while (j >= 0 && datos[j].cedula > key.cedula)
        {
            r.comparaciones++;
            datos[j + 1] = datos[j];
            r.intercambios++;
            j--;
        }

        datos[j + 1] = key;
    }

    auto fin = std::chrono::high_resolution_clock::now();
    r.tiempo_ms =
        std::chrono::duration<double, std::milli>(fin - inicio).count();

    return r;
}

ResultadoOrdenamiento ClinicaService::quickSort(std::vector<Paciente>& datos)
{
    ResultadoOrdenamiento r;

    auto inicio = std::chrono::high_resolution_clock::now();

    std::sort(datos.begin(), datos.end(),
        [](const Paciente& a, const Paciente& b)
        {
            return a.cedula < b.cedula;
        });

    auto fin = std::chrono::high_resolution_clock::now();
    r.tiempo_ms =
        std::chrono::duration<double, std::milli>(fin - inicio).count();

    return r;
}