#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <vector>
using namespace std;

struct Palabra {
    string palabra;
    string traduccion;
    string funcion;
};

vector<Palabra> cargarDiccionario();
void guardarDiccionario(const vector<Palabra>& diccionario);
void agregarVarias();
void mostrar();
void borrar();

int main() {
    int opcion;
    do {
        cout << "\n" << string(50, '=') << "\n";
        cout << "           MENU DICCIONARIO\n";
        cout << string(50, '=') << "\n";
        cout << "1. Ingresar varias palabras\n";
        cout << "2. Mostrar palabras\n";
        cout << "3. Borrar palabra\n";
        cout << "4. Salir\n";
        cout << string(50, '-') << "\n";
        cout << "Opcion: ";
        cin >> opcion;
        cin.ignore();

        switch (opcion) {
            case 1: agregarVarias(); break;
            case 2: mostrar(); break;
            case 3: borrar(); break;
            case 4: cout << "?? Adios!\n"; break;
            default: cout << "? Opcion no valida.\n";
        }
    } while (opcion != 4);

    return 0;
}

// ================== AGREGAR ==================
void agregarVarias() {
    ofstream archivo("diccionario.txt", ios::app);
    if (!archivo) {
        cout << "\n" << string(40, '!') << "\n";
        cout << "? Error al abrir el archivo.\n";
        cout << string(40, '!') << "\n";
        return;
    }

    string palabra, traduccion, funcion;
    cout << "\n" << string(50, '=') << "\n";
    cout << "       INGRESO DE PALABRAS\n";
    cout << string(50, '=') << "\n";
    cout << "Escriba 'fin' para terminar\n";
    cout << string(50, '-') << "\n";

    while (true) {
        cout << "\n" << string(30, '-') << "\n";
        cout << "Palabra: ";
        getline(cin, palabra);
        if (palabra == "fin") break;

        cout << "Traduccion: ";
        getline(cin, traduccion);
        cout << "Funcionalidad: ";
        getline(cin, funcion);

        archivo << palabra << "|" << traduccion << "|" << funcion << endl;
        cout << "? Palabra agregada!\n";
    }

    archivo.close();
    cout << "\n" << string(50, '=') << "\n";
    cout << "? Palabras guardadas correctamente.\n";
    cout << string(50, '=') << "\n";
}

// ================== MOSTRAR ==================
void mostrar() {
    ifstream archivo("diccionario.txt");
    if (!archivo) {
        cout << "\n" << string(40, '!') << "\n";
        cout << "? No se pudo abrir el archivo.\n";
        cout << string(40, '!') << "\n";
        return;
    }

    string linea, palabra, traduccion, funcion;
    int contador = 0;
    
    cout << "\n" << string(70, '=') << "\n";
    cout << "                      DICCIONARIO COMPLETO\n";
    cout << string(70, '=') << "\n";
    cout << left << setw(20) << "PALABRA"
         << setw(25) << "TRADUCCION"
         << "FUNCIONALIDAD\n";
    cout << string(70, '-') << "\n";

    while (getline(archivo, linea)) {
        stringstream ss(linea);
        getline(ss, palabra, '|');
        getline(ss, traduccion, '|');
        getline(ss, funcion);
        cout << left << setw(20) << palabra
             << setw(25) << traduccion
             << funcion << endl;
        contador++;
    }

    cout << string(70, '=') << "\n";
    cout << "Total de palabras: " << contador << "\n";
    cout << string(70, '=') << "\n";
    archivo.close();
}

// ================== BORRAR ==================
void borrar() {
    vector<Palabra> diccionario = cargarDiccionario();
    if (diccionario.empty()) {
        cout << "\n" << string(40, '!') << "\n";
        cout << "?? No hay palabras para borrar.\n";
        cout << string(40, '!') << "\n";
        return;
    }

    cout << "\n" << string(50, '=') << "\n";
    cout << "         ELIMINAR PALABRA\n";
    cout << string(50, '=') << "\n";
    
    string buscar;
    cout << "Ingrese la palabra que desea eliminar: ";
    getline(cin, buscar);

    bool encontrado = false;
    for (auto it = diccionario.begin(); it != diccionario.end(); ++it) {
        if (it->palabra == buscar) {
            diccionario.erase(it);
            encontrado = true;
            break;
        }
    }

    cout << "\n" << string(50, '-') << "\n";
    if (encontrado) {
        guardarDiccionario(diccionario);
        cout << "??? Palabra '" << buscar << "' eliminada correctamente.\n";
    } else {
        cout << "? Palabra '" << buscar << "' no encontrada.\n";
    }
    cout << string(50, '-') << "\n";
}

// ================== FUNCIONES AUXILIARES ==================
vector<Palabra> cargarDiccionario() {
    vector<Palabra> diccionario;
    ifstream archivo("diccionario.txt");
    if (!archivo) return diccionario;

    string linea;
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        Palabra p;
        getline(ss, p.palabra, '|');
        getline(ss, p.traduccion, '|');
        getline(ss, p.funcion);
        if (!p.palabra.empty())
            diccionario.push_back(p);
    }
    archivo.close();
    return diccionario;
}

void guardarDiccionario(const vector<Palabra>& diccionario) {
    ofstream archivo("diccionario.txt", ios::trunc);
    for (const auto& p : diccionario) {
        archivo << p.palabra << "|" << p.traduccion << "|" << p.funcion << endl;
    }
    archivo.close();
}
