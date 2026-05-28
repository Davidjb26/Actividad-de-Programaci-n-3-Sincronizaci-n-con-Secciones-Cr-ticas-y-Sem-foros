#include <iostream>
#include <vector>
#include <thread>
#include <semaphore> // Librería nativa de C++ para semáforos (C++20)

#define NUM_THREADS 5
#define ITERATIONS 1000

// Variable compartida (Recurso crítico)
int contador_compartido = 0;

// Definición del semáforo binario nativo (inicializado en 1)
// Actúa exactamente igual que sem_init(&semaforo, 0, 1)
std::binary_semaphore semaforo(1);

// Función que ejecutarán los hilos
void incrementar_contador(int id) {
    for (int i = 0; i < ITERATIONS; i++) {
        // --- ENTRADA A LA SECCIÓN CRÍTICA ---
        semaforo.acquire(); // Equivalente a sem_wait()
        
        // --- SECCIÓN CRÍTICA ---
        contador_compartido++;
        
        // --- SALIDA DE LA SECCIÓN CRÍTICA ---
        semaforo.release(); // Equivalente a sem_post()
    }
    
    std::cout << "Hilo " << id << ": Finalizo sus " << ITERATIONS << " incrementos.\n";
}

int main() {
    std::vector<std::thread> hilos;

    std::cout << "Iniciando simulacion con " << NUM_THREADS << " hilos...\n";
    std::cout << "Cada hilo incrementara el contador " << ITERATIONS << " veces.\n";
    std::cout << "Valor esperado final: " << (NUM_THREADS * ITERATIONS) << "\n\n";

    // Creación y lanzamiento de los hilos
    for (int i = 0; i < NUM_THREADS; i++) {
        hilos.push_back(std::thread(incrementar_contador, i + 1));
    }

    // Esperar a que todos los hilos terminen (Equivalente a pthread_join)
    for (auto& hilo : hilos) {
        hilo.join();
    }

    // Mostrar resultados finales
    std::cout << "\n--- RESULTADO FINAL ---\n";
    std::cout << "Valor final del contador: " << contador_compartido << "\n";
    
    if (contador_compartido == (NUM_THREADS * ITERATIONS)) {
        std::cout << "¡EXITO! La sincronizacion funciono correctamente.\n";
    } else {
        std::cout << "¡ERROR! Hubo una condicion de carrera.\n";
    }

    return 0;
}