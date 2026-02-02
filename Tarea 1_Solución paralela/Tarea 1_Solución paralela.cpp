// Tarea 1_Solución paralela.cpp : Este archivo contiene un programa para sumar 2 arreglos de dimension 1000.
//

//Declaracion de librerias
#include <iostream>
#include <omp.h>
#include <iomanip>
#include <string>

//Configuracion inicial
#define N 1000    //Tamaño del arreglo
#define chunk 100 //Pedazo para cada hilo

//Definicion de Variables
int mostrar;                                        //Variable para mostrar los resultados
void imprimeArreglo(float* d, float* e, float* f);  //Funcion para imprimir los arreglos
using namespace std;

int main()
{
    //Configuracion inicial y encabezado
    cout << "----------------Este programa suma arreglos en paralelo----------------\n";
    cout << "------------------Creado por Brian Lopez - A01244885-------------------\n\n";
    float a[N], b[N], c[N];
    int i;

    cout << "Los arreglos tienen la cantidad de " << N << " valores\n" << endl;

    //Creacion de arreglos con valores random
    for (i = 0; i < N; i++)
    {
        a[i] = static_cast<float>(rand() % 1000) / 10.0f;
        b[i] = static_cast<float>(rand() % 1000) / 10.0f;
    }
    int pedazos = chunk;

    //Paralelismo
#pragma omp parallel for \
    shared(a, b, c, pedazos) private(i) \
    schedule(static, pedazos)

    for (i = 0; i < N; i++)
        c[i] = a[i] + b[i];

    //Definicion del numero de valores a mostrar
    cout << "Cuantos valores quieres mostrar: ";
    cin >> mostrar;

    //Impresion de arreglos
    cout << "\nImprimiendo los primeros " << mostrar << " valores de los arreglos:  \n" << endl;
    cout << left
        << setw(8) << "Index"
        << setw(13) << "Arreglo A"
        << setw(5) << "+"
        << setw(13) << "Arreglo B"
        << setw(5) << "="
        << setw(10) << "Arreglo C\n";
    cout << "---------------------------------------------------------\n";
    cout << endl;
    imprimeArreglo(a, b, c);

}
 
//Funcion para imprimir los valores de los arreglos
void imprimeArreglo(float* d, float* e, float* f)
{
    for (int x = 0; x < mostrar; x++)
    {
        cout << left
            << setw(8) << x
            << setw(13) << d[x]
            << setw(5) << "+"
            << setw(13) << e[x]
            << setw(5) << "="
            << setw(10) << f[x];
        cout << "\n";
        cout << endl;
    }

}