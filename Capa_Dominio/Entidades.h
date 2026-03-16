#ifndef ENTIDADES_H
#define ENTIDADES_H

#include <string>

namespace ClinicaDominio {

    struct Paciente
    {
        std::string cedula;
        std::string nombre;
        int edad;
        std::string fechaRegistro;
        int prioridad; // 1 = crítico, 2 = urgente, 3 = normal
        std::string tipoSangre;
        std::string diagnosticoAsignado;

        Paciente()
            : cedula(""),
            nombre(""),
            edad(0),
            fechaRegistro(""),
            prioridad(3),
            tipoSangre(""),
            diagnosticoAsignado("") {
        }

        Paciente(const std::string& c,
            const std::string& n,
            int e,
            const std::string& fecha,
            int p,
            const std::string& sangre,
            const std::string& diagnostico)
            : cedula(c),
            nombre(n),
            edad(e),
            fechaRegistro(fecha),
            prioridad(p),
            tipoSangre(sangre),
            diagnosticoAsignado(diagnostico) {
        }
    };

    struct Consulta
    {
        long long idConsulta;
        std::string cedulaPaciente;
        std::string fecha;
        std::string medicoTratante;
        std::string diagnostico;
        int gravedad; // 1 - 5
        double costo;

        Consulta()
            : idConsulta(0),
            cedulaPaciente(""),
            fecha(""),
            medicoTratante(""),
            diagnostico(""),
            gravedad(1),
            costo(0.0) {
        }

        Consulta(long long id,
            const std::string& cedula,
            const std::string& f,
            const std::string& medico,
            const std::string& diag,
            int g,
            double c)
            : idConsulta(id),
            cedulaPaciente(cedula),
            fecha(f),
            medicoTratante(medico),
            diagnostico(diag),
            gravedad(g),
            costo(c) {
        }
    };

    struct NodoDiagnostico
    {
        std::string enfermedad;
        int frecuencia;
        NodoDiagnostico* izquierda;
        NodoDiagnostico* derecha;

        explicit NodoDiagnostico(const std::string& enf)
            : enfermedad(enf),
            frecuencia(1),
            izquierda(nullptr),
            derecha(nullptr) {
        }
    };

}

#endif