#include "MainWindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QString>
#include <algorithm>
#include <vector>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), generador(42)
{
    construirInterfaz();
    conectarEventos();

    lblResultado->setText("Aún no se ha realizado ninguna búsqueda.");
    lblTiempoLineal->setText("");
    lblTiempoBinario->setText("");
    lblResultadosExtras->setText("");
}

void MainWindow::construirInterfaz()
{
    setWindowTitle("Sistema de Gestión Clínica");
    resize(1180, 820);

    tabs = new QTabWidget(this);
    setCentralWidget(tabs);

    construirModuloAtencion();
    construirModuloBusqueda();
    construirModuloDiagnosticos();
    construirModuloRendimiento();
}

void MainWindow::construirModuloAtencion()
{
    tabAtencion = new QWidget();
    auto layout = new QVBoxLayout(tabAtencion);

    auto form = new QGridLayout();

    txtCedula = new QLineEdit();
    txtNombre = new QLineEdit();

    spinPrioridad = new QSpinBox();
    spinPrioridad->setRange(1, 3);

    form->addWidget(new QLabel("Cédula"), 0, 0);
    form->addWidget(txtCedula, 0, 1);

    form->addWidget(new QLabel("Nombre"), 1, 0);
    form->addWidget(txtNombre, 1, 1);

    form->addWidget(new QLabel("Prioridad (1 crítico - 3 normal)"), 2, 0);
    form->addWidget(spinPrioridad, 2, 1);

    btnRegistrarPaciente = new QPushButton("Registrar paciente");
    btnAtenderPaciente = new QPushButton("Atender siguiente paciente");
    btnGenerarDatos = new QPushButton("Generar pacientes de prueba");

    auto botones = new QHBoxLayout();
    botones->addWidget(btnRegistrarPaciente);
    botones->addWidget(btnAtenderPaciente);
    botones->addWidget(btnGenerarDatos);

    tablaPacientes = new QTableWidget();
    tablaPacientes->setColumnCount(3);
    tablaPacientes->setHorizontalHeaderLabels({ "Cedula", "Nombre", "Prioridad" });
    tablaPacientes->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    layout->addLayout(form);
    layout->addLayout(botones);
    layout->addWidget(tablaPacientes);

    tabs->addTab(tabAtencion, "Gestión de pacientes");
}

void MainWindow::construirModuloBusqueda()
{
    tabBusqueda = new QWidget();
    auto layout = new QVBoxLayout(tabBusqueda);

    auto topCedula = new QHBoxLayout();
    txtBusquedaCedula = new QLineEdit();
    btnBuscarPaciente = new QPushButton("Buscar por cédula");
    topCedula->addWidget(new QLabel("Cédula exacta"));
    topCedula->addWidget(txtBusquedaCedula);
    topCedula->addWidget(btnBuscarPaciente);

    auto topNombre = new QHBoxLayout();
    txtBusquedaNombre = new QLineEdit();
    btnBuscarNombre = new QPushButton("Buscar por nombre");
    topNombre->addWidget(new QLabel("Nombre parcial"));
    topNombre->addWidget(txtBusquedaNombre);
    topNombre->addWidget(btnBuscarNombre);

    auto topEdad = new QHBoxLayout();
    spinEdadMin = new QSpinBox();
    spinEdadMax = new QSpinBox();
    spinEdadMin->setRange(0, 120);
    spinEdadMax->setRange(0, 120);
    spinEdadMin->setValue(18);
    spinEdadMax->setValue(60);
    btnBuscarEdad = new QPushButton("Buscar por rango de edad");
    topEdad->addWidget(new QLabel("Edad min"));
    topEdad->addWidget(spinEdadMin);
    topEdad->addWidget(new QLabel("Edad max"));
    topEdad->addWidget(spinEdadMax);
    topEdad->addWidget(btnBuscarEdad);

    auto topPrioridad = new QHBoxLayout();
    comboBusquedaPrioridad = new QComboBox();
    comboBusquedaPrioridad->addItems({ "1", "2", "3" });
    btnBuscarPrioridad = new QPushButton("Buscar por prioridad");
    topPrioridad->addWidget(new QLabel("Prioridad"));
    topPrioridad->addWidget(comboBusquedaPrioridad);
    topPrioridad->addWidget(btnBuscarPrioridad);

    auto topGravedad = new QHBoxLayout();
    comboBusquedaGravedad = new QComboBox();
    comboBusquedaGravedad->addItems({ "1", "2", "3", "4", "5" });
    btnBuscarGravedad = new QPushButton("Buscar consultas por gravedad");
    topGravedad->addWidget(new QLabel("Gravedad consulta"));
    topGravedad->addWidget(comboBusquedaGravedad);
    topGravedad->addWidget(btnBuscarGravedad);

    lblResultado = new QLabel();
    lblTiempoLineal = new QLabel();
    lblTiempoBinario = new QLabel();
    lblResultadosExtras = new QLabel();

    layout->addLayout(topCedula);
    layout->addLayout(topNombre);
    layout->addLayout(topEdad);
    layout->addLayout(topPrioridad);
    layout->addLayout(topGravedad);
    layout->addWidget(lblResultado);
    layout->addWidget(lblTiempoLineal);
    layout->addWidget(lblTiempoBinario);
    layout->addWidget(lblResultadosExtras);

    tabs->addTab(tabBusqueda, "Búsqueda de pacientes");
}

void MainWindow::construirModuloDiagnosticos()
{
    tabDiagnosticos = new QWidget();
    auto layout = new QVBoxLayout(tabDiagnosticos);

    btnActualizarArbol = new QPushButton("Actualizar árbol de diagnósticos");

    arbolDiagnosticos = new QTreeWidget();
    arbolDiagnosticos->setHeaderLabel("Diagnósticos registrados");

    layout->addWidget(btnActualizarArbol);
    layout->addWidget(arbolDiagnosticos);

    tabs->addTab(tabDiagnosticos, "Diagnósticos");
}

void MainWindow::construirModuloRendimiento()
{
    tabRendimiento = new QWidget();
    auto layout = new QVBoxLayout(tabRendimiento);

    comboTamanoDatos = new QComboBox();
    comboTamanoDatos->addItems({ "500", "5000", "50000", "200000" });

    btnEjecutarAnalisis = new QPushButton("Ejecutar análisis de rendimiento");

    auto top = new QHBoxLayout();
    top->addWidget(new QLabel("Cantidad de registros"));
    top->addWidget(comboTamanoDatos);
    top->addWidget(btnEjecutarAnalisis);

    tablaResultados = new QTableWidget();
    tablaResultados->setColumnCount(4);
    tablaResultados->setHorizontalHeaderLabels(
        { "Algoritmo", "Comparaciones", "Intercambios", "Tiempo(ms)" });
    tablaResultados->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    lblGraficaTitulo = new QLabel("Gráfica comparativa de tiempos");
    lblGraficaTitulo->setStyleSheet("font-weight: bold; font-size: 14px; margin-top: 10px;");

    lblBubbleTiempo = new QLabel("Bubble Sort");
    lblSelectionTiempo = new QLabel("Selection Sort");
    lblInsertionTiempo = new QLabel("Insertion Sort");
    lblQuickTiempo = new QLabel("Quick Sort");

    barBubble = new QProgressBar();
    barSelection = new QProgressBar();
    barInsertion = new QProgressBar();
    barQuick = new QProgressBar();

    barBubble->setTextVisible(true);
    barSelection->setTextVisible(true);
    barInsertion->setTextVisible(true);
    barQuick->setTextVisible(true);

    barBubble->setMinimum(0);
    barSelection->setMinimum(0);
    barInsertion->setMinimum(0);
    barQuick->setMinimum(0);

    auto gridGrafica = new QGridLayout();
    gridGrafica->addWidget(lblBubbleTiempo, 0, 0);
    gridGrafica->addWidget(barBubble, 0, 1);

    gridGrafica->addWidget(lblSelectionTiempo, 1, 0);
    gridGrafica->addWidget(barSelection, 1, 1);

    gridGrafica->addWidget(lblInsertionTiempo, 2, 0);
    gridGrafica->addWidget(barInsertion, 2, 1);

    gridGrafica->addWidget(lblQuickTiempo, 3, 0);
    gridGrafica->addWidget(barQuick, 3, 1);

    layout->addLayout(top);
    layout->addWidget(tablaResultados);
    layout->addWidget(lblGraficaTitulo);
    layout->addLayout(gridGrafica);

    tabs->addTab(tabRendimiento, "Laboratorio de rendimiento");
}

void MainWindow::conectarEventos()
{
    connect(btnRegistrarPaciente, &QPushButton::clicked, this, [this]() {
        if (txtCedula->text().isEmpty() || txtNombre->text().isEmpty())
        {
            QMessageBox::warning(this, "Datos incompletos",
                "Debe ingresar cédula y nombre.");
            return;
        }

        Paciente p(
            txtCedula->text().toStdString(),
            txtNombre->text().toStdString(),
            30,
            "2026-03-13",
            spinPrioridad->value(),
            "O+",
            "Consulta general"
        );

        clinica.encolar(p);
        clinica.insertarDiagnostico(p.diagnosticoAsignado);

        Consulta c(
            static_cast<long long>(clinica.obtenerPacientesEnCola().size()),
            p.cedula,
            "2026-03-13",
            "Dr. Hernandez",
            p.diagnosticoAsignado,
            p.prioridad == 1 ? 5 : (p.prioridad == 2 ? 3 : 1),
            25000.0
        );
        clinica.registrarConsulta(c);

        actualizarTablaPacientes();
        });

    connect(btnAtenderPaciente, &QPushButton::clicked, this, [this]() {
        if (clinica.estaVacia())
        {
            QMessageBox::information(this, "Cola vacía",
                "No hay pacientes en espera.");
            return;
        }

        Paciente p = clinica.desencolar();

        QMessageBox::information(this, "Paciente atendido",
            QString::fromStdString(p.nombre));

        actualizarTablaPacientes();
        });

    connect(btnGenerarDatos, &QPushButton::clicked, this, [this]() {
        auto pacientes = generador.generarPacientes(50);
        auto consultas = generador.generarConsultas(50);

        for (auto& p : pacientes)
        {
            clinica.encolar(p);
            clinica.insertarDiagnostico(p.diagnosticoAsignado);
        }

        for (auto& c : consultas)
        {
            clinica.registrarConsulta(c);
        }

        actualizarTablaPacientes();
        });

    connect(btnBuscarPaciente, &QPushButton::clicked, this, [this]() {
        if (txtBusquedaCedula->text().isEmpty())
        {
            QMessageBox::information(this, "Búsqueda",
                "Debe ingresar una cédula para buscar.");
            return;
        }

        ejecutarBusqueda();
        });

    connect(btnBuscarNombre, &QPushButton::clicked, this, [this]() {
        auto pacientes = clinica.obtenerPacientesEnCola();
        auto resultados = clinica.buscarPorNombre(
            pacientes,
            txtBusquedaNombre->text().toStdString());

        lblResultadosExtras->setText(
            "Búsqueda por nombre: " + QString::number(resultados.size()) + " resultado(s).");
        });

    connect(btnBuscarEdad, &QPushButton::clicked, this, [this]() {
        auto pacientes = clinica.obtenerPacientesEnCola();
        auto resultados = clinica.buscarPorEdad(
            pacientes,
            spinEdadMin->value(),
            spinEdadMax->value());

        lblResultadosExtras->setText(
            "Búsqueda por rango de edad: " + QString::number(resultados.size()) + " resultado(s).");
        });

    connect(btnBuscarPrioridad, &QPushButton::clicked, this, [this]() {
        auto pacientes = clinica.obtenerPacientesEnCola();
        int prioridad = comboBusquedaPrioridad->currentText().toInt();

        auto resultados = clinica.buscarPorPrioridad(pacientes, prioridad);

        lblResultadosExtras->setText(
            "Búsqueda por prioridad: " + QString::number(resultados.size()) + " resultado(s).");
        });

    connect(btnBuscarGravedad, &QPushButton::clicked, this, [this]() {
        int gravedad = comboBusquedaGravedad->currentText().toInt();
        auto resultados = clinica.buscarConsultasPorGravedad(gravedad);

        lblResultadosExtras->setText(
            "Consultas por gravedad: " + QString::number(resultados.size()) + " resultado(s).");
        });

    connect(btnActualizarArbol, &QPushButton::clicked, this, [this]() {
        actualizarArbolDiagnosticos();
        });

    connect(btnEjecutarAnalisis, &QPushButton::clicked, this, [this]() {
        ejecutarLaboratorio();
        });
}

void MainWindow::actualizarTablaPacientes()
{
    auto pacientes = clinica.obtenerPacientesEnCola();

    tablaPacientes->setRowCount(static_cast<int>(pacientes.size()));

    for (int i = 0; i < static_cast<int>(pacientes.size()); i++)
    {
        tablaPacientes->setItem(i, 0, new QTableWidgetItem(
            QString::fromStdString(pacientes[i].cedula)));

        tablaPacientes->setItem(i, 1, new QTableWidgetItem(
            QString::fromStdString(pacientes[i].nombre)));

        tablaPacientes->setItem(i, 2, new QTableWidgetItem(
            QString::number(pacientes[i].prioridad)));
    }
}

void MainWindow::actualizarArbolDiagnosticos()
{
    arbolDiagnosticos->clear();

    auto area = new QTreeWidgetItem(arbolDiagnosticos);
    area->setText(0, "Medicina General");

    auto especialidad = new QTreeWidgetItem(area);
    especialidad->setText(0, "Diagnósticos");

    auto datos = clinica.recorridoInorden();

    for (auto& d : datos)
    {
        auto item = new QTreeWidgetItem(especialidad);
        item->setText(0, QString::fromStdString(d));
    }

    arbolDiagnosticos->expandAll();
}

void MainWindow::ejecutarBusqueda()
{
    auto pacientes = clinica.obtenerPacientesEnCola();

    if (pacientes.empty())
    {
        QMessageBox::information(this, "Búsqueda",
            "No hay pacientes registrados.");
        return;
    }

    std::string cedula = txtBusquedaCedula->text().toStdString();

    auto r1 = clinica.busquedaLineal(pacientes, cedula);

    auto ordenados = pacientes;
    clinica.quickSort(ordenados);

    auto r2 = clinica.busquedaBinaria(ordenados, cedula);

    lblResultado->setText("Índice encontrado: " + QString::number(r1.indice));

    lblTiempoLineal->setText(
        "Búsqueda lineal → comparaciones: "
        + QString::number(r1.comparaciones)
        + " tiempo: "
        + QString::number(r1.tiempo_ms, 'f', 4)
        + " ms");

    lblTiempoBinario->setText(
        "Búsqueda binaria → comparaciones: "
        + QString::number(r2.comparaciones)
        + " tiempo: "
        + QString::number(r2.tiempo_ms, 'f', 4)
        + " ms");
}

void MainWindow::ejecutarLaboratorio()
{
    int cantidad = comboTamanoDatos->currentText().toInt();

    auto datos = generador.generarPacientes(cantidad);

    tablaResultados->setRowCount(8);

    auto bubble = datos;
    auto r1 = clinica.bubbleSort(bubble);

    auto selection = datos;
    auto r2 = clinica.selectionSort(selection);

    auto insertion = datos;
    auto r3 = clinica.insertionSort(insertion);

    auto quick = datos;
    auto r4 = clinica.quickSort(quick);

    tablaResultados->setItem(0, 0, new QTableWidgetItem("Bubble Sort"));
    tablaResultados->setItem(0, 1, new QTableWidgetItem(QString::number(r1.comparaciones)));
    tablaResultados->setItem(0, 2, new QTableWidgetItem(QString::number(r1.intercambios)));
    tablaResultados->setItem(0, 3, new QTableWidgetItem(QString::number(r1.tiempo_ms, 'f', 4)));

    tablaResultados->setItem(1, 0, new QTableWidgetItem("Selection Sort"));
    tablaResultados->setItem(1, 1, new QTableWidgetItem(QString::number(r2.comparaciones)));
    tablaResultados->setItem(1, 2, new QTableWidgetItem(QString::number(r2.intercambios)));
    tablaResultados->setItem(1, 3, new QTableWidgetItem(QString::number(r2.tiempo_ms, 'f', 4)));

    tablaResultados->setItem(2, 0, new QTableWidgetItem("Insertion Sort"));
    tablaResultados->setItem(2, 1, new QTableWidgetItem(QString::number(r3.comparaciones)));
    tablaResultados->setItem(2, 2, new QTableWidgetItem(QString::number(r3.intercambios)));
    tablaResultados->setItem(2, 3, new QTableWidgetItem(QString::number(r3.tiempo_ms, 'f', 4)));

    tablaResultados->setItem(3, 0, new QTableWidgetItem("Quick Sort"));
    tablaResultados->setItem(3, 1, new QTableWidgetItem(QString::number(r4.comparaciones)));
    tablaResultados->setItem(3, 2, new QTableWidgetItem(QString::number(r4.intercambios)));
    tablaResultados->setItem(3, 3, new QTableWidgetItem(QString::number(r4.tiempo_ms, 'f', 4)));

    std::vector<int> tamanos = { 500, 5000, 50000, 200000 };
    for (int i = 0; i < static_cast<int>(tamanos.size()); i++)
    {
        auto curvaDatos = generador.generarPacientes(tamanos[i]);
        auto inicio = std::chrono::high_resolution_clock::now();
        clinica.quickSort(curvaDatos);
        auto fin = std::chrono::high_resolution_clock::now();
        double tiempo = std::chrono::duration<double, std::milli>(fin - inicio).count();

        tablaResultados->setItem(4 + i, 0, new QTableWidgetItem("Curva " + QString::number(tamanos[i])));
        tablaResultados->setItem(4 + i, 1, new QTableWidgetItem("-"));
        tablaResultados->setItem(4 + i, 2, new QTableWidgetItem("-"));
        tablaResultados->setItem(4 + i, 3, new QTableWidgetItem(QString::number(tiempo, 'f', 4)));
    }

    double maxTiempo = std::max(
        std::max(r1.tiempo_ms, r2.tiempo_ms),
        std::max(r3.tiempo_ms, r4.tiempo_ms)
    );

    int maxBarra = (maxTiempo <= 0.0) ? 1 : static_cast<int>(maxTiempo * 1000.0);
    if (maxBarra < 1) maxBarra = 1;

    barBubble->setMaximum(maxBarra);
    barSelection->setMaximum(maxBarra);
    barInsertion->setMaximum(maxBarra);
    barQuick->setMaximum(maxBarra);

    barBubble->setValue(static_cast<int>(r1.tiempo_ms * 1000.0));
    barSelection->setValue(static_cast<int>(r2.tiempo_ms * 1000.0));
    barInsertion->setValue(static_cast<int>(r3.tiempo_ms * 1000.0));
    barQuick->setValue(static_cast<int>(r4.tiempo_ms * 1000.0));

    barBubble->setFormat(QString::number(r1.tiempo_ms, 'f', 4) + " ms");
    barSelection->setFormat(QString::number(r2.tiempo_ms, 'f', 4) + " ms");
    barInsertion->setFormat(QString::number(r3.tiempo_ms, 'f', 4) + " ms");
    barQuick->setFormat(QString::number(r4.tiempo_ms, 'f', 4) + " ms");
}