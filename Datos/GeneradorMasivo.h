#ifndef GENERADORMASIVO_H
#define GENERADORMASIVO_H

#include <vector>
#include <string>
#include <random>
#include "../Capa_Dominio/Entidades.h"

using namespace ClinicaDominio;

class GeneradorMasivo
{
private:
    std::mt19937 rng;

    std::vector<std::string> nombres = {
        "Carlos", "Maria", "Jose", "Ana", "Luis", "Laura", "Pedro", "Lucia",
        "Miguel", "Sofia", "Andres", "Valeria", "Juan", "Daniela", "Ricardo",
        "Paola", "Fernando", "Camila", "Roberto", "Isabella"
    };

    std::vector<std::string> apellidos = {
        "Gonzalez", "Rodriguez", "Perez", "Martinez", "Lopez", "Sanchez",
        "Ramirez", "Torres", "Flores", "Rivera", "Castro", "Vargas"
    };

    std::vector<std::string> tiposSangre = {
        "O+", "O-", "A+", "A-", "B+", "B-", "AB+", "AB-"
    };

    std::vector<std::string> diagnosticos = {
        "Gripe", "Dolor abdominal", "Fiebre", "Control general",
        "Dolor toracico", "Infeccion", "Migraña", "Chequeo medico"
    };

    std::vector<std::string> medicos = {
        "Dr. Hernandez", "Dra. Vargas", "Dr. Castro", "Dra. Ramirez"
    };

public:
    explicit GeneradorMasivo(unsigned int seed = 42)
    {
        rng.seed(seed);
    }

    std::string generarNombreAleatorio()
    {
        std::uniform_int_distribution<int> distNom(0, static_cast<int>(nombres.size()) - 1);
        std::uniform_int_distribution<int> distApe(0, static_cast<int>(apellidos.size()) - 1);

        return nombres[distNom(rng)] + " " + apellidos[distApe(rng)];
    }

    std::vector<std::string> generarCedulasUnicas(int cantidad)
    {
        std::vector<std::string> cedulas;
        cedulas.reserve(cantidad);

        for (int i = 0; i < cantidad; i++)
            cedulas.push_back("V" + std::to_string(1000000 + i));

        return cedulas;
    }

    std::vector<Paciente> generarPacientes(int cantidad)
    {
        std::vector<Paciente> pacientes;
        pacientes.reserve(cantidad);

        auto cedulas = generarCedulasUnicas(cantidad);

        std::uniform_int_distribution<int> edadDist(1, 90);
        std::uniform_int_distribution<int> prioridadDist(1, 3);
        std::uniform_int_distribution<int> sangreDist(0, static_cast<int>(tiposSangre.size()) - 1);
        std::uniform_int_distribution<int> diagDist(0, static_cast<int>(diagnosticos.size()) - 1);

        for (int i = 0; i < cantidad; i++)
        {
            pacientes.emplace_back(
                cedulas[i],
                generarNombreAleatorio(),
                edadDist(rng),
                "2026-03-13",
                prioridadDist(rng),
                tiposSangre[sangreDist(rng)],
                diagnosticos[diagDist(rng)]
            );
        }

        return pacientes;
    }

    std::vector<Consulta> generarConsultas(int cantidad)
    {
        std::vector<Consulta> consultas;
        consultas.reserve(cantidad);

        std::uniform_int_distribution<int> gravedadDist(1, 5);
        std::uniform_real_distribution<double> costoDist(15000.0, 120000.0);
        std::uniform_int_distribution<int> medicoDist(0, static_cast<int>(medicos.size()) - 1);
        std::uniform_int_distribution<int> diagDist(0, static_cast<int>(diagnosticos.size()) - 1);

        for (int i = 0; i < cantidad; i++)
        {
            consultas.emplace_back(
                i + 1,
                "V" + std::to_string(1000000 + i),
                "2026-03-13",
                medicos[medicoDist(rng)],
                diagnosticos[diagDist(rng)],
                gravedadDist(rng),
                costoDist(rng)
            );
        }

        return consultas;
    }
};

#endif