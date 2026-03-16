#pragma once

#include <QMainWindow>
#include <QTabWidget>
#include <QLineEdit>
#include <QSpinBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTreeWidget>
#include <QLabel>
#include <QComboBox>
#include <QProgressBar>

#include "../Capa_Logica/ClinicaService.h"
#include "../Datos/GeneradorMasivo.h"

class MainWindow : public QMainWindow
{
public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    ClinicaService clinica;
    GeneradorMasivo generador;

    QTabWidget* tabs;

    QWidget* tabAtencion;
    QWidget* tabBusqueda;
    QWidget* tabDiagnosticos;
    QWidget* tabRendimiento;

    QLineEdit* txtCedula;
    QLineEdit* txtNombre;
    QSpinBox* spinPrioridad;

    QPushButton* btnRegistrarPaciente;
    QPushButton* btnAtenderPaciente;
    QPushButton* btnGenerarDatos;

    QTableWidget* tablaPacientes;

    QLineEdit* txtBusquedaCedula;
    QLineEdit* txtBusquedaNombre;
    QSpinBox* spinEdadMin;
    QSpinBox* spinEdadMax;
    QComboBox* comboBusquedaPrioridad;
    QComboBox* comboBusquedaGravedad;

    QPushButton* btnBuscarPaciente;
    QPushButton* btnBuscarNombre;
    QPushButton* btnBuscarEdad;
    QPushButton* btnBuscarPrioridad;
    QPushButton* btnBuscarGravedad;

    QLabel* lblResultado;
    QLabel* lblTiempoLineal;
    QLabel* lblTiempoBinario;
    QLabel* lblResultadosExtras;

    QTreeWidget* arbolDiagnosticos;
    QPushButton* btnActualizarArbol;

    QComboBox* comboTamanoDatos;
    QPushButton* btnEjecutarAnalisis;

    QTableWidget* tablaResultados;

    QLabel* lblGraficaTitulo;
    QLabel* lblBubbleTiempo;
    QLabel* lblSelectionTiempo;
    QLabel* lblInsertionTiempo;
    QLabel* lblQuickTiempo;

    QProgressBar* barBubble;
    QProgressBar* barSelection;
    QProgressBar* barInsertion;
    QProgressBar* barQuick;

private:
    void construirInterfaz();
    void construirModuloAtencion();
    void construirModuloBusqueda();
    void construirModuloDiagnosticos();
    void construirModuloRendimiento();

    void conectarEventos();

    void actualizarTablaPacientes();
    void actualizarArbolDiagnosticos();

    void ejecutarBusqueda();
    void ejecutarLaboratorio();
};