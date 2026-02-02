#include "pch.h"
#include <iostream>
#include <iomanip>
#include <random>
#include <limits>
#include <omp.h>

#define N 1000
#define MOSTRAR 10
#define DEBUG_PRINT 20

// -----------------------------
// Utilidades
// -----------------------------
void imprimirArreglo(const float* arr, const char* nombre, int n = MOSTRAR) {
    std::cout << "\n" << nombre << " (primeros " << n << " elementos):\n";
    for (int i = 0; i < n; i++) {
        std::cout << nombre << "[" << std::setw(2) << i << "] = "
            << std::fixed << std::setprecision(2) << arr[i] << "\n";
    }
}

int leerOpcion() {
    int op;
    std::cout << "Como deseas llenar los arreglos?\n";
    std::cout << "1) Aleatorio\n";
    std::cout << "2) Capturar por usuario\n";
    std::cout << "Opcion: ";
    std::cin >> op;

    while (std::cin.fail() || (op != 1 && op != 2)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Opcion invalida. Escribe 1 o 2.\nOpcion: ";
        std::cin >> op;
    }
    return op;
}

void llenarAleatorio(float* A, float* B, int n) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(0.0f, 100.0f);

    for (int i = 0; i < n; i++) {
        A[i] = dist(gen);
        B[i] = dist(gen);
    }
}

void llenarPorUsuario(float* A, float* B, int n) {
    std::cout << "\nCaptura valores para A:\n";
    for (int i = 0; i < n; i++) {
        std::cout << "A[" << i << "]: ";
        std::cin >> A[i];
    }

    std::cout << "\nCaptura valores para B:\n";
    for (int i = 0; i < n; i++) {
        std::cout << "B[" << i << "]: ";
        std::cin >> B[i];
    }
}

// -----------------------------
// Programa principal
// -----------------------------
int main() {
    std::cout << "SUMA DE ARREGLOS EN PARALELO CON OPENMP\n";
    std::cout << "N = " << N << " elementos\n";
    std::cout << "Threads disponibles: " << omp_get_max_threads() << "\n\n";

    float A[N], B[N], C[N];

    // 1) Llenado de arreglos
    int opcion = leerOpcion();
    if (opcion == 1) {
        llenarAleatorio(A, B, N);
        std::cout << "\nArreglos llenados con valores aleatorios.\n";
    }
    else {
        llenarPorUsuario(A, B, N);
        std::cout << "\nArreglos llenados por el usuario.\n";
    }

    // 2) For paralelo con OpenMP + impresión de hilos
    std::cout << "\nEjecucion paralela (mostrando primeras "
        << DEBUG_PRINT << " sumas):\n";

#pragma omp parallel for schedule(static,1)
    for (int i = 0; i < N; i++) {
        int tid = omp_get_thread_num();
        C[i] = A[i] + B[i];

        // Mostrar solo algunas sumas
        if (i < DEBUG_PRINT) {
#pragma omp critical
            {
                std::cout << "Thread " << tid
                    << " -> C[" << i << "] = "
                    << std::fixed << std::setprecision(2)
                    << A[i] << " + " << B[i]
                    << " = " << C[i] << "\n";
            }
        }
    }

    // 3) Imprimir parte de los arreglos
    imprimirArreglo(A, "A");
    imprimirArreglo(B, "B");
    imprimirArreglo(C, "C");

    // 4) Verificación simple
    bool correcto = true;
    for (int i = 0; i < N; i++) {
        if (C[i] != (A[i] + B[i])) {
            correcto = false;
            break;
        }
    }

    std::cout << "\nVerificacion: "
        << (correcto ? "CORRECTO (C = A + B)\n" : "INCORRECTO\n");

    return 0;
}
