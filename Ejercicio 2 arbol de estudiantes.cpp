/******************************************************************************

                              Online C++ Compiler.
               Code, Compile, Run and Debug C++ program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/


#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

//  Estructura del nodo

struct Estudiante {
    int matricula;
    string nombre;
    float promedio;
    Estudiante* izq;
    Estudiante* der;

    Estudiante(int mat, const string& nom, float prom)
        : matricula(mat), nombre(nom), promedio(prom), izq(nullptr), der(nullptr) {}
};


//  Clase del Árbol

class ArbolEstudiantes {
private:
    Estudiante* raiz;


    Estudiante* insertar(Estudiante* nodo, int mat, const string& nom, float prom) {
        if (nodo == nullptr)
            return new Estudiante(mat, nom, prom);
        if (prom < nodo->promedio)
            nodo->izq = insertar(nodo->izq, mat, nom, prom);
        else
            nodo->der = insertar(nodo->der, mat, nom, prom);
        return nodo;
    }


    void inorden(Estudiante* nodo) const {
        if (nodo == nullptr) return;
        inorden(nodo->izq);
        cout << "  " << left << setw(10) << nodo->matricula
             << setw(25) << nodo->nombre
             << fixed << setprecision(2) << nodo->promedio << "\n";
        inorden(nodo->der);
    }

    void mayores85(Estudiante* nodo) const {
        if (nodo == nullptr) return;
        mayores85(nodo->izq);
        if (nodo->promedio > 85)
            cout << "  " << left << setw(10) << nodo->matricula
                 << setw(25) << nodo->nombre
                 << fixed << setprecision(2) << nodo->promedio << "\n";
        mayores85(nodo->der);
    }


    int contarEnRiesgo(Estudiante* nodo) const {
        if (nodo == nullptr) return 0;
        int cuenta = (nodo->promedio < 70) ? 1 : 0;
        return cuenta + contarEnRiesgo(nodo->izq) + contarEnRiesgo(nodo->der);
    }

    void liberar(Estudiante* nodo) {
        if (nodo == nullptr) return;
        liberar(nodo->izq);
        liberar(nodo->der);
        delete nodo;
    }

public:
    ArbolEstudiantes() : raiz(nullptr) {}
    ~ArbolEstudiantes() { liberar(raiz); }

    // a) Insertar estudiante
    void insertar(int mat, const string& nom, float prom) {
        raiz = insertar(raiz, mat, nom, prom);
        cout << "  Estudiante \"" << nom << "\" insertado correctamente.\n";
    }

    // b) Mostrar todos ordenados por promedio
    void mostrarOrdenados() const {
        if (raiz == nullptr) { cout << "  El árbol está vacío.\n"; return; }
        cout << "\n  " << left << setw(10) << "Matricula"
             << setw(25) << "Nombre"
             << "Promedio\n";
        cout << "  " << string(45, '-') << "\n";
        inorden(raiz);
    }

    // c) Mostrar estudiantes con promedio > 85
    void mostrarMayores85() const {
        if (raiz == nullptr) { cout << "  El árbol está vacío.\n"; return; }
        cout << "\n  " << left << setw(10) << "Matricula"
             << setw(25) << "Nombre"
             << "Promedio\n";
        cout << "  " << string(45, '-') << "\n";
        mayores85(raiz);
    }

    // d) Contar estudiantes en riesgo
    int contarEnRiesgo() const {
        return contarEnRiesgo(raiz);
    }
};

//  Menú principal

void mostrarMenu() {
    cout << "\n╔══════════════════════════════════════╗\n";
    cout << "║   ÁRBOL DE CALIFICACIONES            ║\n";
    cout << "╠══════════════════════════════════════╣\n";
    cout << "║  1. Insertar estudiante              ║\n";
    cout << "║  2. Mostrar por promedio (ordenado)  ║\n";
    cout << "║  3. Mostrar con promedio > 85        ║\n";
    cout << "║  4. Contar estudiantes en riesgo     ║\n";
    cout << "║  5. Salir                            ║\n";
    cout << "╚══════════════════════════════════════╝\n";
    cout << "  Opción: ";
}

int main() {
    ArbolEstudiantes arbol;
    int opcion;

    do {
        mostrarMenu();
        cin >> opcion;
        cin.ignore();

        switch (opcion) {
            case 1: {
                int mat;
                string nom;
                float prom;
                cout << "\n  -- Insertar Estudiante --\n";
                cout << "  Matrícula : "; cin >> mat; cin.ignore();
                cout << "  Nombre    : "; getline(cin, nom);
                cout << "  Promedio  : "; cin >> prom; cin.ignore();

                if (prom < 0 || prom > 100) {
                    cout << "  ✗ Promedio inválido (debe ser 0-100).\n";
                } else {
                    arbol.insertar(mat, nom, prom);
                }
                break;
            }
            case 2:
                cout << "\n  -- Estudiantes ordenados por promedio --\n";
                arbol.mostrarOrdenados();
                break;
            case 3:
                cout << "\n  -- Estudiantes con promedio > 85 --\n";
                arbol.mostrarMayores85();
                break;
            case 4: {
                int riesgo = arbol.contarEnRiesgo();
                cout << "\n  -- Estudiantes en riesgo (promedio < 70) --\n";
                cout << "  Total: " << riesgo << " estudiante(s) en riesgo académico.\n";
                break;
            }
            case 5:
                cout << "\n  Saliendo del programa...\n\n";
                break;
            default:
                cout << "  Opción no válida.\n";
        }
    } while (opcion != 5);

    return 0;
}