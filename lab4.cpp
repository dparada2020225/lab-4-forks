/****************************************************
 * Universidad del Valle de Guatemala
 * Departamento de Ciencia de la Computación
 * Autor: Denil José Parada Cabrera - 24761
 * Fecha: 12/08/2025
 * Descripción: Laboratorio de programación con fork() en C++
 *              que incluye creacion de procesos jerarquias
 *              sincronizacion y control de procesos zombie
 ****************************************************/

#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>
#include <ctime>
using namespace std;

// este menu es el que se muestra al inicio para escoger que actividad correr
void mostrarMenu() {
    cout << "\n========================================" << endl;
    cout << "   LABORATORIO 04 - PROGRAMACION FORK" << endl;
    cout << "========================================" << endl;
    cout << "1. Actividad I: Primer Hijo" << endl;
    cout << "2. Actividad II: Dos hijos, dos tareas" << endl;
    cout << "3. Actividad III: Jerarquía de procesos (nieto)" << endl;
    cout << "4. Actividad IV: Multiprocesamiento y reloj" << endl;
    cout << "5. Actividad V: Control de procesos zombies" << endl;
    cout << "6. Actividad VI: Múltiples procesos hijos" << endl;
    cout << "0. Salir" << endl;
    cout << "========================================" << endl;
    cout << "Seleccione una opción: ";
}

// actividad 1 crea un hijo y muestra sus pids y luego el padre espera que termine
void actividadI() {
    cout << "\n=== Actividad I: Primer Hijo ===" << endl;
    
    pid_t pid = fork();
    
    if (pid == 0) {
        // aqui es el hijo
        cout << "HIJO: Mi PID es " << getpid() << endl;
        cout << "HIJO: El PID de mi padre es " << getppid() << endl;
        cout << "HIJO: Durmiendo por 3 segundos..." << endl;
        sleep(3);
        cout << "HIJO: Terminando..." << endl;
        exit(0);
    } else if (pid > 0) {
        // aqui es el padre
        cout << "PADRE: He creado un hijo con PID " << pid << endl;
        cout << "PADRE: Esperando a que termine el hijo..." << endl;
        wait(NULL);
        cout << "PADRE: El hijo ha terminado." << endl;
    } else {
        perror("Error en fork()");
    }
}

// actividad 2 crea 2 hijos uno imprime numeros y el otro letras
void actividadII() {
    cout << "\n=== Actividad II: Dos hijos, dos tareas ===" << endl;
    
    pid_t pid1, pid2;
    
    // primer hijo
    pid1 = fork();
    if (pid1 == 0) {
        // hijo 1 imprime del 1 al 5 con espera de 1 seg
        sleep(1); 
        cout << "HIJO 1: Contando del 1 al 5:" << endl;
        for (int i = 1; i <= 5; i++) {
            cout << "HIJO 1: " << i << endl;
            sleep(1);
        }
        cout << "HIJO 1: Terminando..." << endl;
        exit(0);
    } else if (pid1 > 0) {
        // segundo hijo
        pid2 = fork();
        if (pid2 == 0) {
            // hijo 2 imprime letras A-E
            sleep(7);
            cout << "HIJO 2: Imprimiendo letras A-E:" << endl;
            for (char c = 'A'; c <= 'E'; c++) {
                cout << "HIJO 2: " << c << endl;
                sleep(1);
            }
            cout << "HIJO 2: Terminando..." << endl;
            exit(0);
        } else if (pid2 > 0) {
            // padre espera a ambos hijos
            cout << "PADRE: He creado dos hijos con PIDs " << pid1 << " y " << pid2 << endl;
            cout << "PADRE: Esperando a que terminen ambos hijos..." << endl;
            wait(NULL); 
            wait(NULL); 
            cout << "PADRE: Ambos hijos han terminado." << endl;
        } else {
            perror("Error en segundo fork()");
        }
    } else {
        perror("Error en primer fork()");
    }
}

// actividad 3 crea un hijo y ese hijo crea un nieto el hijo espera al nieto
void actividadIII() {
    cout << "\n=== Actividad III: Jerarquía de procesos {nieto} ===" << endl;
    
    pid_t pid_hijo, pid_nieto;
    
    pid_hijo = fork();
    
    if (pid_hijo == 0) {
        // aqui es el hijo
        cout << "HIJO: Mi PID es " << getpid() << ", mi padre es " << getppid() << endl;
        
        pid_nieto = fork();
        if (pid_nieto == 0) {
            // aqui es el nieto
            cout << "NIETO: Mi PID es " << getpid() << ", mi padre es " << getppid() << endl;
            cout << "NIETO: Durmiendo por 2 segundos..." << endl;
            sleep(2);
            cout << "NIETO: Terminando..." << endl;
            exit(0);
        } else if (pid_nieto > 0) {
            // el hijo espera al nieto
            cout << "HIJO: Esperando al nieto con PID " << pid_nieto << endl;
            wait(NULL);
            cout << "HIJO: El nieto ha terminado. Ahora termino yo." << endl;
            exit(0);
        } else {
            perror("Error en fork() del nieto");
        }
    } else if (pid_hijo > 0) {
        // aqui es el padre
        cout << "PADRE: Mi PID es " << getpid() << ", he creado un hijo con PID " << pid_hijo << endl;
        cout << "PADRE: Esperando al hijo..." << endl;
        wait(NULL);
        cout << "PADRE: El hijo ha terminado. Ahora termino yo." << endl;
    } else {
        perror("Error en fork() del hijo");
    }
}

// actividad 4 crea 3 hijos y no los espera
void actividadIV() {
    cout << "\n=== Actividad IV: Multiprocesamiento y reloj ===" << endl;
    
    pid_t pid1, pid2, pid3;
    
    // primer hijo
    pid1 = fork();
    if (pid1 == 0) {
        for (int i = 0; i < 3; i++) {
            cout << "HIJO 1: Mensaje " << (i+1) << " - PID: " << getpid() << endl;
            sleep(1);
        }
        exit(0);
    }
    
    // segundo hijo
    pid2 = fork();
    if (pid2 == 0) {
        for (int i = 0; i < 3; i++) {
            cout << "HIJO 2: Mensaje " << (i+1) << " - PID: " << getpid() << endl;
            sleep(1);
        }
        exit(0);
    }
    
    // tercer hijo
    pid3 = fork();
    if (pid3 == 0) {
        for (int i = 0; i < 3; i++) {
            cout << "HIJO 3: Mensaje " << (i+1) << " - PID: " << getpid() << endl;
            sleep(1);
        }
        exit(0);
    }
    
    // el padre no espera a ningun hijo
    cout << "PADRE: He creado 3 hijos. No voy a esperarlos. Terminando..." << endl;
}

// actividad 5 muestra un proceso zombie y luego como evitarlo
void actividadV() {
    cout << "\n=== Actividad V: Control de procesos zombies ===" << endl;
    
    cout << "Parte 1: Sin wait() - Creando proceso zombie" << endl;
    
    pid_t pid = fork();
    
    if (pid == 0) {
        // hijo termina rapido
        cout << "HIJO: Mi PID es " << getpid() << ", terminando rápidamente..." << endl;
        exit(0);
    } else if (pid > 0) {
        // padre no hace wait
        cout << "PADRE: He creado un hijo con PID " << pid << endl;
        cout << "PADRE: Durmiendo por 10 segundos SIN hacer wait()..." << endl;
        sleep(10);
        cout << "PADRE: Ahora voy a hacer wait() para limpiar el zombie..." << endl;
        wait(NULL);
        cout << "PADRE: Proceso zombie limpiado." << endl;
    } else {
        perror("Error en fork()");
    }
    
    cout << "\nParte 2: Con wait() - Sin proceso zombie" << endl;
    
    pid = fork();
    if (pid == 0) {
        cout << "HIJO: Mi PID es " << getpid() << ", terminando rápidamente..." << endl;
        exit(0);
    } else if (pid > 0) {
        cout << "PADRE: He creado un hijo con PID " << pid << endl;
        cout << "PADRE: Haciendo wait() inmediatamente..." << endl;
        wait(NULL);
        cout << "PADRE: Hijo terminado correctamente, no hay zombie." << endl;
    } else {
        perror("Error en fork()");
    }
}

// actividad 6 crea varios hijos segun el numero que el usuario diga y los espera
void actividadVI() {
    cout << "\n=== Actividad VI: Creación de múltiples procesos hijos y espera de su finalización  ===" << endl;
    
    int n;
    cout << "Ingrese la cantidad de hijos a crear (máximo 10): ";
    cin >> n;
    
    if (n <= 0 || n > 10) {
        cout << "Número inválido. Debe estar entre 1 y 10." << endl;
        return;
    }
    
    // para random
    srand(time(NULL));
    
    cout << "PADRE: Creando " << n << " procesos hijos..." << endl;
    
    // ciclo para crear hijos
    for (int i = 0; i < n; i++) {
        pid_t pid = fork();
        
        if (pid == 0) {
            // hijo con tiempo random
            int tiempo_dormir = (rand() % 5) + 1;
            cout << "Soy el hijo " << (i+1) << " con PID " << getpid() << endl;
            cout << "HIJO " << (i+1) << ": Voy a dormir por " << tiempo_dormir << " segundos..." << endl;
            sleep(tiempo_dormir);
            cout << "HIJO " << (i+1) << ": Terminando..." << endl;
            exit(0);
        } else if (pid < 0) {
            perror("Error en fork()");
            return;
        }
        // si es padre sigue creando
    }
    
    // padre espera a todos
    cout << "PADRE: Esperando a que terminen todos los hijos..." << endl;
    
    int hijos_terminados = 0;
    while (hijos_terminados < n) {
        wait(NULL);
        hijos_terminados++;
        cout << "PADRE: Un hijo ha terminado (" << hijos_terminados << "/" << n << ")" << endl;
    }
    
    cout << "PADRE: Todos los hijos han terminado." << endl;
}

// main para mostrar el menu y ejecutar la opcion que el usuario pida
int main() {
    int opcion;
    
    do {
        mostrarMenu();
        cin >> opcion;
        
        switch(opcion) {
            case 1:
                actividadI();
                break;
            case 2:
                actividadII();
                break;
            case 3:
                actividadIII();
                break;
            case 4:
                actividadIV();
                break;
            case 5:
                actividadV();
                break;
            case 6:
                actividadVI();
                break;
            case 0:
                cout << "Saliendo del programa..." << endl;
                break;
            default:
                cout << "Opción inválida. Intente de nuevo." << endl;
        }
        
        if (opcion != 0) {
            cout << "\nPresione Enter para continuar...";
            cin.ignore();
            cin.get();
        }
        
    } while (opcion != 0);
    
    return 0;
}