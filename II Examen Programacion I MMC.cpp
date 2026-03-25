#include <iostream>
using namespace std;

// Constantes para el programa
const int Max = 300;
const int Dias = 7;
const int Horas = 8;

// Arreglos para los pacientes
int idPaciente[Max];
string nombrePaciente[Max];
int totalPacientes = 0;

// Arreglos para los médicos
string nombreMedico[Max];
string especialidad[Max];
int totalMedicos = 0;

// Calendario para brindar las citas
string citas[Dias][Horas];

// Arreglo para guardar el indice del doctor asignado
int citasDoctor[Dias][Horas]; 

// Para los reportes de pacientes por dia y citas de los medicos 
int pacientesPorDia[Dias] = {0};
int citasPorMedico[Max] = {0};

// Para datos de Enfermedades
string enfermedades[220];
int contadorEnfermedades[220];
int totalEnfermedades = 0;

// Para mostrar los días de la semana
string diasSemana[Dias] = {"Lunes", "Martes", "Miércoles", "Jueves", "Viernes", "Sábado", "Domingo"};

// Para buscar el paciente
bool buscarPaciente(string nombre) {
for (int i = 0; i < totalPacientes; i++)
if (nombrePaciente[i] == nombre)
return true;
return false;
}

// Para agregar pacientes
void agregarPaciente() {
cout << "\n-Registro de Paciente -\n";

if (totalPacientes >= Max) {
cout << "El limite se ha alcanzado\n";
return;
}

int id;
cout << "Ingrese ID: ";
cin >> id;

cin.ignore();
string nombre;
cout << "Ingrese el nombre: ";
getline(cin, nombre);

if (buscarPaciente(nombre)) {
cout << "Paciente ya existe\n";
return;
}

idPaciente[totalPacientes] = id;
nombrePaciente[totalPacientes] = nombre;
totalPacientes++;
cout << "Paciente se ha registrado correctamente\n";
}

// Para mostrar los pacientes
void mostrarPacientes() {
cout << "\n- Lista de Pacientes -\n";
for (int i = 0; i < totalPacientes; i++) {
cout << "ID: " << idPaciente[i]
<< " Nombre: " << nombrePaciente[i] << endl;
}
}

// Para agregar medicos
void agregarMedico() {
cout << "\n- Registro de Medico -\n";

if (totalMedicos >= Max) {
cout << "El limite se ha alcanzado\n";
return;
}

cin.ignore();
string nombre, area;
cout << "Nombre: ";
getline(cin, nombre);
cout << "Especialidad: ";
getline(cin, area);

nombreMedico[totalMedicos] = nombre;
especialidad[totalMedicos] = area;
totalMedicos++;
cout << "Medico registrado\n";
}

// Para mostrar los medicos
void mostrarMedicos() {
cout << "\n- Lista de Medicos -\n";
for (int i = 0; i < totalMedicos; i++) {
cout << nombreMedico[i] << " - " << especialidad[i] << endl;
}
}

// Para registrar la enfermedad
void registrarEnfermedad() {
cin.ignore();
string enfermedadingresada;
cout << "Ingrese enfermedad: ";
getline(cin, enfermedadingresada);

for (int i = 0; i < totalEnfermedades; i++) {
if (enfermedades[i] == enfermedadingresada) {
contadorEnfermedades[i]++;
return;
}
}

enfermedades[totalEnfermedades] = enfermedadingresada;
contadorEnfermedades[totalEnfermedades] = 1;
totalEnfermedades++;
}

// Para agendar las citas
void agendarCita() {
string nombre, diaNombre;
int hora, dia = -1;

cout << "\n- Agendar Cita -\n";

cin.ignore();
cout << "Nombre del paciente: ";
getline(cin, nombre);

if (!buscarPaciente(nombre)) {
cout << "Paciente no encontrado\n";
return;
}

cout << "Ingrese el día de la cita (Lunes a Domingo): ";
getline(cin, diaNombre);

for (int i = 0; i < Dias; i++) {
if (diaNombre == diasSemana[i]) {
dia = i;
break;
}
}

if (dia == -1) {
cout << "Dia invalido\n";
return;
}

cout << "Ingrese hora de la cita (8-15): ";
cin >> hora;

if (hora < 8 || hora > 15) {
cout << "Hora invalida\n";
return;
}

int horaIndice = hora - 8;

if (citas[dia][horaIndice] != "") {
cout << "Espacio ocupado\n";
return;
}

if (totalMedicos == 0) {
cout << "No hay medicos registrados\n";
return;
}

// Seleccionar doctor
cout << "Seleccione medico:\n";
for (int i = 0; i < totalMedicos; i++) {
cout << i << ". " << nombreMedico[i] << " - " << especialidad[i] << endl;
}
int docIndice;
cin >> docIndice;
if (docIndice < 0 || docIndice >= totalMedicos) {
cout << "Medico invalido\n";
return;
}

citas[dia][horaIndice] = nombre;
citasDoctor[dia][horaIndice] = docIndice;
pacientesPorDia[dia]++;
citasPorMedico[docIndice]++;

cout << "Cita agendada\n";

registrarEnfermedad();
}

// Para cancelar la cita
void cancelarCita() {
string diaNombre;
int hora, dia = -1;

cout << "\n- Cancelar Cita -\n";

cin.ignore();
cout << "Ingrese el día de la cita (Lunes a Domingo): ";
getline(cin, diaNombre);

for (int i = 0; i < Dias; i++) {
if (diaNombre == diasSemana[i]) {
dia = i;
break;
}
}

if (dia == -1) {
cout << "Dia invalido\n";
return;
}

cout << "Ingrese hora de la cita (8-15): ";
cin >> hora;

if (hora < 8 || hora > 15) {
cout << "Hora invalida\n";
return;
}

int horaIndice = hora - 8;

if (citas[dia][horaIndice] == "") {
cout << "No hay cita en esa fecha/hora\n";
} else {
int docIndice = citasDoctor[dia][horaIndice];
citas[dia][horaIndice] = "";
citasDoctor[dia][horaIndice] = -1;
pacientesPorDia[dia]--;
citasPorMedico[docIndice]--;
cout << "Cita cancelada\n";
}
}

// Para mostrar las citas dadas
void mostrarCitas() {
cout << "\n- Calendario -\n";

for (int f = 0; f < Dias; f++) {
cout << diasSemana[f] << ":\n";
for (int c = 0; c < Horas; c++) {
int horaInicio = 8 + c;
cout << "Hora " << horaInicio << ":00 - ";
if (citas[f][c] == "")
cout << "Libre";
else {
int docIndice = citasDoctor[f][c];
cout << citas[f][c];
if (docIndice >= 0)
cout << " (Medico: " << nombreMedico[docIndice] << ")";
}
cout << endl;
}
cout << endl;
}
}

// Para los reportes de pacientes por dia y citas por medico
void reportePacientesPorDia() {
cout << "\n-- Pacientes por Dia --\n";
for (int i = 0; i < Dias; i++) {
cout << diasSemana[i] << ": " << pacientesPorDia[i] << endl;
}
}

void reporteMedicos() {
cout << "\n- Citas por Medico -\n";
for (int i = 0; i < totalMedicos; i++) {
cout << nombreMedico[i] << ": " << citasPorMedico[i] << endl;
}
}

void reporteEnfermedades() {
cout << "\n- Enfermedades mas comunes -\n";
for (int i = 0; i < totalEnfermedades; i++) {
cout << enfermedades[i] << ": " << contadorEnfermedades[i] << endl;
}
}

// Menu para los reportes
void menuReportes() {
int opcionseleccionada;

do {
cout << "\n-- Reportes --\n";
cout << "1. Pacientes por dia\n";
cout << "2. Citas por medico\n";
cout << "3. Enfermedades mas comunes\n";
cout << "4. Volver\n";
cout << "Seleccione: ";
cin >> opcionseleccionada;

switch(opcionseleccionada) {
case 1: reportePacientesPorDia(); break;
case 2: reporteMedicos(); break;
case 3: reporteEnfermedades(); break;
}

} while(opcionseleccionada != 4);
}

// Para inicio del menu principal
void menu() {
int opcion;

do {
cout << "\n== Clinica de UTC ==\n";
cout << "1. Registrar paciente\n";
cout << "2. Ver pacientes\n";
cout << "3. Registrar medico\n";
cout << "4. Ver medicos\n";
cout << "5. Agendar cita\n";
cout << "6. Ver citas\n";
cout << "7. Cancelar cita\n";
cout << "8. Reportes\n";
cout << "9. Salir\n";
cout << "Seleccione: ";
cin >> opcion;

switch (opcion) {
case 1: agregarPaciente(); break;
case 2: mostrarPacientes(); break;
case 3: agregarMedico(); break;
case 4: mostrarMedicos(); break;
case 5: agendarCita(); break;
case 6: mostrarCitas(); break;
case 7: cancelarCita(); break;
case 8: menuReportes(); break;
case 9: cout << "Saliendo...\n"; break;
default: cout << "Opcion invalida\n";
}

} while (opcion != 9);
}

// Inicio del main
int main() {
menu();
return 0;
}

