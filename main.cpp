#include <iostream>
#include <string>
#include <random>
#include <cctype>

using namespace std;

// Conjunto de caracteres permitidos
const string conjuntoCaracteres = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*";

// Generador aleatorio global
random_device rd;
mt19937 generador(rd());

// Función para seleccionar un carácter aleatorio del conjunto
char seleccionarCaracterAleatorio(const string &conjunto)
{
    uniform_int_distribution<> distribucion(0, conjunto.length() - 1);
    return conjunto[distribucion(generador)];
}

// Función recursiva para generar contraseña
string generarContrasenaRecursiva(int longitud, const string &conjunto)
{
    if (longitud <= 0)
    {
        return "";
    }
    char caracter = seleccionarCaracterAleatorio(conjunto);
    return caracter + generarContrasenaRecursiva(longitud - 1, conjunto);
}

// Función iterativa para generar contraseña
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

// Validación básica de seguridad: debe contener al menos una mayúscula, una minúscula, un número y un símbolo
bool validarSeguridad(const string &contrasena)
{
    bool mayuscula = false, minuscula = false, numero = false, simbolo = false;

    for (char c : contrasena)
    {
        if (isupper(c))
            mayuscula = true;
        else if (islower(c))
            minuscula = true;
        else if (isdigit(c))
            numero = true;
        else
            simbolo = true;
    }

    return mayuscula && minuscula && numero && simbolo;
}

// Menú principal
void mostrarMenu()
{
    cout << "\n:::: Generador de Password Seguro ::::\n";
    cout << "1. Generar password (recursivo)\n";
    cout << "2. Generar password (iterativo)\n";
    cout << "3. Salir\n";
    cout << "Seleccione una opcion: ";
}

int main()
{
    int opcion = 0;

    while (true)
    {
        mostrarMenu();
        cin >> opcion;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Entrada invalida. Intente nuevamente.\n";
            continue;
        }

        if (opcion == 3)
        {
            cout << "Saliendo del programa...\n";
            break;
        }

        if (opcion != 1 && opcion != 2)
        {
            cout << "Opcion invalida. Intente nuevamente.\n";
            continue;
        }

        int longitud;
        cout << "Ingrese la longitud deseada (minimo 8): ";
        cin >> longitud;

        if (cin.fail() || longitud < 8)
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Error: la longitud debe ser un numero entero mayor o igual a 8.\n";
            continue;
        }

        if (conjuntoCaracteres.empty())
        {
            cout << "Error: el conjunto de caracteres esta vacío.\n";
            continue;
        }

        string contrasena = (opcion == 1)
                                ? generarContrasenaRecursiva(longitud, conjuntoCaracteres)
                                : generarContrasenaIterativa(longitud, conjuntoCaracteres);

        cout << "Password generado: " << contrasena << endl;

        if (validarSeguridad(contrasena))
        {
            cout << "El password cumple con los criterios de seguridad.\n";
        }
        else
        {
            cout << "Advertencia: el password no cumple con todos los criterios de seguridad.\n";
        }
    }

    return 0;
}