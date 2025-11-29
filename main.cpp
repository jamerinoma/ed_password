#include <iostream>
#include <string>
#include <random>
#include <chrono>
using namespace std;
using namespace std::chrono;

// Conjunto de caracteres permitido
const string conjuntoCaracteres = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*";

// Generador aleatorio global
random_device rd;
mt19937 generador(rd());

// Contador de llamadas recursivas
int contadorRecursivo = 0;

// -----------------------------
// Seleccionar un caracter aleatorio
// -----------------------------
char seleccionarCaracterAleatorio(const string &conjunto)
{
    uniform_int_distribution<> distribucion(0, conjunto.length() - 1);
    return conjunto[distribucion(generador)];
}

// -----------------------------
// Generacion recursiva de contrasena
// -----------------------------
string generarContrasenaRecursiva(int longitud, const string &conjunto)
{
    contadorRecursivo++;
    if (longitud <= 0)
    {
        return "";
    }
    char caracter = seleccionarCaracterAleatorio(conjunto);
    return caracter + generarContrasenaRecursiva(longitud - 1, conjunto);
}

// -----------------------------
// Generacion iterativa de contrasena
// -----------------------------
string generarContrasenaIterativa(int longitud, const string &conjunto)
{
    string contrasena = "";
    uniform_int_distribution<> distribucion(0, conjunto.length() - 1);
    for (int i = 0; i < longitud; ++i)
    {
        contrasena += conjunto[distribucion(generador)];
    }
    return contrasena;
}

// -----------------------------
// Menu principal
// -----------------------------
void mostrarMenu()
{
    cout << "\n=== GENERADOR DE CONTRASENAS SEGURAS ===\n";
    cout << "1. Generar contrasena (recursiva)\n";
    cout << "2. Generar contrasena (iterativa)\n";
    cout << "3. Salir\n";
    cout << "Seleccione una opcion: ";
}

int main()
{
    int opcion, longitud;
    char continuar;

    do
    {
        mostrarMenu();
        cin >> opcion;

        if (opcion == 3)
        {
            cout << "Saliendo...\n";
            break;
        }

        switch (opcion)
        {
        case 1:
            cout << "Ingrese la longitud deseada (minimo 1): ";
            cin >> longitud;
            if (longitud <= 0)
            {
                cout << "Error: longitud invalida.\n";
                break;
            }
            if (conjuntoCaracteres.empty())
            {
                cout << "Error: conjunto de caracteres vacio.\n";
                break;
            }
            contadorRecursivo = 0;
            {
                auto inicio = high_resolution_clock::now();
                string contrasena = generarContrasenaRecursiva(longitud, conjuntoCaracteres);
                auto fin = high_resolution_clock::now();
                auto duracion = duration_cast<microseconds>(fin - inicio).count();

                cout << "Contrasena recursiva generada: " << contrasena << endl;
                cout << "Numero de llamadas recursivas: " << contadorRecursivo << endl;
                cout << "Tiempo de ejecucion: " << duracion << " microsegundos\n";
            }
            break;

        case 2:
            cout << "Ingrese la longitud deseada (minimo 1): ";
            cin >> longitud;
            if (longitud <= 0)
            {
                cout << "Error: longitud invalida.\n";
                break;
            }
            if (conjuntoCaracteres.empty())
            {
                cout << "Error: conjunto de caracteres vacio.\n";
                break;
            }
            {
                auto inicio = high_resolution_clock::now();
                string contrasena = generarContrasenaIterativa(longitud, conjuntoCaracteres);
                auto fin = high_resolution_clock::now();
                auto duracion = duration_cast<microseconds>(fin - inicio).count();

                cout << "Contrasena iterativa generada: " << contrasena << endl;
                cout << "Tiempo de ejecucion: " << duracion << " microsegundos\n";
            }
            break;

        default:
            cout << "Opcion invalida.\n El programa va a cerrarse.\n";
        }

        // Preguntar si desea continuar
        cout << "\nDesea continuar (s/n): ";
        cin >> continuar;

    } while (continuar == 's' || continuar == 'S');

    cout << "Programa finalizado.\n";
    return 0;
}